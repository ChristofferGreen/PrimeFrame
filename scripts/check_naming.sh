#!/usr/bin/env bash
set -euo pipefail

RootDir="${1:-$(pwd)}"

if [[ ! -d "${RootDir}" ]]; then
  echo "error: root directory not found: ${RootDir}" >&2
  exit 2
fi

declare -a ScanDirs=("include" "src" "examples" "benchmarks")
declare -a Files=()

for scanDir in "${ScanDirs[@]}"; do
  if [[ -d "${RootDir}/${scanDir}" ]]; then
    while IFS= read -r relPath; do
      Files+=("${RootDir}/${relPath}")
    done < <(cd "${RootDir}" && rg --files "${scanDir}" -g '*.h' -g '*.hpp' -g '*.cpp' -g '*.cc' -g '*.cxx')
  fi
done

if [[ ${#Files[@]} -eq 0 ]]; then
  echo "Naming check skipped: no source files under include/src/examples/benchmarks."
  exit 0
fi

ViolationsFile="$(mktemp)"
trap 'rm -f "${ViolationsFile}"' EXIT

perl - "${ViolationsFile}" "${Files[@]}" <<'PERL'
use strict;
use warnings;

my $out_file = shift @ARGV;
open my $out, '>', $out_file or die "failed to open violations file: $!";

sub is_pascal_case {
  my ($name) = @_;
  return $name =~ /^[A-Z][A-Za-z0-9]*$/;
}

sub is_lower_camel_case {
  my ($name) = @_;
  return $name =~ /^[a-z][A-Za-z0-9]*$/;
}

sub is_lower_snake_case {
  my ($name) = @_;
  return $name =~ /^[a-z][a-z0-9_]*$/;
}

sub report {
  my ($out, $file, $line_no, $kind, $name) = @_;
  print {$out} "${file}:${line_no}: ${kind}: ${name}\n";
}

for my $file (@ARGV) {
  open my $in, '<', $file or die "failed to read $file: $!";
  my $line_no = 0;
  while (my $line = <$in>) {
    $line_no++;
    my $code = $line;
    $code =~ s{//.*$}{};
    $code =~ s{/\*.*\*/}{}g;
    next if $code =~ /^\s*$/;
    next if $code =~ /^\s*#/;
    next if $code =~ /^\s*(?:if|for|while|switch|return|else|do|catch)\b/;

    if ($code =~ /^\s*(?:class|struct|enum(?:\s+class)?)\s+([A-Za-z_][A-Za-z0-9_]*)\b/) {
      my $name = $1;
      if (!is_pascal_case($name)) {
        report($out, $file, $line_no, "type should be PascalCase", $name);
      }
    }

    if ($code =~ /^\s*using\s+([A-Za-z_][A-Za-z0-9_]*)\s*=/) {
      my $name = $1;
      if (!is_pascal_case($name)) {
        report($out, $file, $line_no, "alias should be PascalCase", $name);
      }
    }

    if ($code =~ /^\s*(?:inline\s+)?(?:static\s+)?constexpr\b[^;{}()]*\b([A-Za-z_][A-Za-z0-9_]*)\s*(?:=|;)/) {
      my $name = $1;
      if ($name =~ /^k[A-Z]/) {
        report($out, $file, $line_no, "constant should not use k-prefix", $name);
      } elsif (!is_pascal_case($name)) {
        report($out, $file, $line_no, "constant should be PascalCase", $name);
      }
    }

    if ($code =~ /^\s*(?:inline\s+)?(?:static\s+)?(?:constinit|const)\b[^;{}()]*\b([A-Za-z_][A-Za-z0-9_]*)\s*=/) {
      my $name = $1;
      if ($name =~ /^k[A-Z]/) {
        report($out, $file, $line_no, "constant should not use k-prefix", $name);
      } elsif (!is_pascal_case($name)) {
        report($out, $file, $line_no, "constant should be PascalCase", $name);
      }
    }

    if ($code =~ /^\s*(?:inline\s+)?(?:virtual\s+)?(?:static\s+)?(?:constexpr\s+)?(?:friend\s+)?[A-Za-z_][A-Za-z0-9_:<>,\s*&]*\s+([A-Za-z_][A-Za-z0-9_]*)\s*\([^;{}]*\)\s*(?:const\b[^;{}]*)?(?:;|\{|noexcept|override|final)/) {
      my $name = $1;
      next if $name =~ /^(if|for|while|switch|return|catch)$/;
      next if $name =~ /^[A-Z][A-Za-z0-9]*$/; # constructors are intentionally excluded from this check

      my $is_scoped_method = ($code =~ /[A-Za-z_][A-Za-z0-9_:]*::\Q$name\E\s*\(/);
      my $allow_snake = ($file =~ /\.cpp$/) && !$is_scoped_method;
      my $is_ok = is_lower_camel_case($name) || ($allow_snake && is_lower_snake_case($name));
      if (!$is_ok) {
        report($out, $file, $line_no, "function should be lowerCamelCase", $name);
      }
    }
  }
  close $in;
}

close $out;
PERL

if [[ -s "${ViolationsFile}" ]]; then
  echo "Naming policy violations found:"
  cat "${ViolationsFile}"
  exit 1
fi

echo "Naming policy check passed."
