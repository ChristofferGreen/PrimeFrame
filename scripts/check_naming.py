#!/usr/bin/env python3
from __future__ import annotations

import argparse
import collections
import json
import pathlib
import re
import shlex
import subprocess
import sys
from dataclasses import dataclass
from typing import Any


SCAN_DIRS = ("include", "src", "examples", "benchmarks")
SCAN_GLOBS = ("*.h", "*.hpp", "*.cpp", "*.cc", "*.cxx")
SCANNED_EXTENSIONS = {".h", ".hpp", ".cc", ".cpp", ".cxx"}
SOURCE_EXTENSIONS = {".cc", ".cpp", ".cxx"}
HEADER_EXTENSIONS = {".h", ".hpp"}
MAX_INCLUDE_SEARCH_DEPTH = 8
KEYWORDS = {
    "alignas",
    "alignof",
    "and",
    "and_eq",
    "asm",
    "auto",
    "bitand",
    "bitor",
    "bool",
    "break",
    "case",
    "catch",
    "char",
    "char8_t",
    "char16_t",
    "char32_t",
    "class",
    "compl",
    "concept",
    "const",
    "consteval",
    "constexpr",
    "constinit",
    "const_cast",
    "continue",
    "co_await",
    "co_return",
    "co_yield",
    "decltype",
    "default",
    "delete",
    "do",
    "double",
    "dynamic_cast",
    "else",
    "enum",
    "explicit",
    "export",
    "extern",
    "false",
    "float",
    "for",
    "friend",
    "goto",
    "if",
    "inline",
    "int",
    "long",
    "mutable",
    "namespace",
    "new",
    "noexcept",
    "not",
    "not_eq",
    "nullptr",
    "operator",
    "or",
    "or_eq",
    "private",
    "protected",
    "public",
    "register",
    "reinterpret_cast",
    "requires",
    "return",
    "short",
    "signed",
    "sizeof",
    "static",
    "static_assert",
    "static_cast",
    "struct",
    "switch",
    "template",
    "this",
    "thread_local",
    "throw",
    "true",
    "try",
    "typedef",
    "typeid",
    "typename",
    "union",
    "unsigned",
    "using",
    "virtual",
    "void",
    "volatile",
    "wchar_t",
    "while",
    "xor",
    "xor_eq",
}
FUNCTION_DISALLOWED_NAMES = {
    "if",
    "for",
    "while",
    "switch",
    "return",
    "catch",
    "sizeof",
    "alignof",
    "decltype",
    "requires",
}
TRAILING_FUNCTION_QUALIFIERS = {
    "const",
    "constexpr",
    "consteval",
    "volatile",
    "noexcept",
    "override",
    "final",
    "&",
    "&&",
}


@dataclass(frozen=True)
class Token:
    text: str
    line: int


@dataclass(frozen=True)
class Scope:
    kind: str
    name: str | None = None
    anonymous: bool = False


@dataclass(frozen=True)
class CompileCommand:
    directory: pathlib.Path
    file: pathlib.Path
    arguments: list[str]


def is_pascal_case(name: str) -> bool:
    return bool(name) and name[0].isupper() and "_" not in name and name.replace("_", "").isalnum()


def is_lower_camel_case(name: str) -> bool:
    return bool(name) and name[0].islower() and "_" not in name and name.isalnum()


def is_lower_snake_case(name: str) -> bool:
    if not name or not name[0].islower():
        return False
    return all(ch.islower() or ch.isdigit() or ch == "_" for ch in name)


def is_identifier(text: str) -> bool:
    if not text:
        return False
    if not (text[0].isalpha() or text[0] == "_"):
        return False
    return all(ch.isalnum() or ch == "_" for ch in text)


def strip_comments_strings_and_directives(source: str) -> str:
    out: list[str] = []
    i = 0
    line_start = True
    in_block_comment = False
    in_line_comment = False
    in_string: str | None = None
    in_preprocessor = False
    preprocessor_escaped = False

    while i < len(source):
        ch = source[i]
        nxt = source[i + 1] if i + 1 < len(source) else ""

        if in_line_comment:
            if ch == "\n":
                in_line_comment = False
                line_start = True
                out.append(ch)
            else:
                out.append(" ")
            i += 1
            continue

        if in_block_comment:
            if ch == "*" and nxt == "/":
                out.append(" ")
                out.append(" ")
                i += 2
                in_block_comment = False
            else:
                out.append("\n" if ch == "\n" else " ")
                line_start = ch == "\n"
                i += 1
            continue

        if in_string:
            if ch == "\\":
                out.append(" ")
                if nxt:
                    out.append(" " if nxt != "\n" else "\n")
                    if nxt == "\n":
                        line_start = True
                    i += 2
                else:
                    i += 1
                continue
            if ch == in_string:
                in_string = None
                out.append(" ")
            else:
                out.append("\n" if ch == "\n" else " ")
                line_start = ch == "\n"
            i += 1
            continue

        if in_preprocessor:
            if ch == "\n":
                out.append(ch)
                line_start = True
                if not preprocessor_escaped:
                    in_preprocessor = False
                preprocessor_escaped = False
            else:
                preprocessor_escaped = ch == "\\"
                out.append(" ")
            i += 1
            continue

        if line_start and ch in " \t\r":
            out.append(ch)
            i += 1
            continue
        if line_start and ch == "#":
            in_preprocessor = True
            preprocessor_escaped = False
            out.append(" ")
            i += 1
            continue

        line_start = ch == "\n"

        if ch == "/" and nxt == "/":
            in_line_comment = True
            out.append(" ")
            out.append(" ")
            i += 2
            continue
        if ch == "/" and nxt == "*":
            in_block_comment = True
            out.append(" ")
            out.append(" ")
            i += 2
            continue
        if ch == '"' or ch == "'":
            in_string = ch
            out.append(" ")
            i += 1
            continue

        out.append(ch)
        i += 1

    return "".join(out)


def tokenize(source: str) -> list[Token]:
    tokens: list[Token] = []
    line = 1
    i = 0
    multi = {"::", "->", "<=", ">=", "==", "!=", "&&", "||", "<<", ">>"}

    while i < len(source):
        ch = source[i]
        if ch == "\n":
            line += 1
            i += 1
            continue
        if ch.isspace():
            i += 1
            continue
        pair = source[i : i + 2]
        if pair in multi:
            tokens.append(Token(pair, line))
            i += 2
            continue
        if ch.isalpha() or ch == "_":
            start = i
            i += 1
            while i < len(source) and (source[i].isalnum() or source[i] == "_"):
                i += 1
            tokens.append(Token(source[start:i], line))
            continue
        if ch.isdigit():
            start = i
            i += 1
            while i < len(source) and (source[i].isalnum() or source[i] in "._'"):
                i += 1
            tokens.append(Token(source[start:i], line))
            continue
        tokens.append(Token(ch, line))
        i += 1

    return tokens


def classify_scope_open(chunk: list[Token]) -> Scope:
    if not chunk:
        return Scope("block")

    texts = [token.text for token in chunk]
    last_namespace = -1
    for i, text in enumerate(texts):
        if text == "namespace":
            last_namespace = i
    if last_namespace >= 0:
        j = last_namespace + 1
        while j < len(texts) and texts[j] in {"inline", "::"}:
            j += 1
        if j < len(texts) and is_identifier(texts[j]):
            return Scope("namespace", name=texts[j], anonymous=False)
        return Scope("namespace", name=None, anonymous=True)

    for keyword in ("class", "struct", "union"):
        last = -1
        for i, text in enumerate(texts):
            if text == keyword:
                last = i
        if last >= 0 and last + 1 < len(texts) and is_identifier(texts[last + 1]):
            return Scope(keyword, name=texts[last + 1], anonymous=False)

    last_enum = -1
    for i, text in enumerate(texts):
        if text == "enum":
            last_enum = i
    if last_enum >= 0:
        j = last_enum + 1
        if j < len(texts) and texts[j] in {"class", "struct"}:
            j += 1
        if j < len(texts) and is_identifier(texts[j]):
            return Scope("enum", name=texts[j], anonymous=False)
        return Scope("enum", name=None, anonymous=False)

    return Scope("block")


def find_function_candidate(chunk: list[Token]) -> tuple[str, int, int, int] | None:
    if not chunk:
        return None

    open_indices: list[int] = []
    depth = 0
    for idx, token in enumerate(chunk):
        if token.text == "(":
            if depth == 0:
                open_indices.append(idx)
            depth += 1
        elif token.text == ")" and depth > 0:
            depth -= 1
    if not open_indices:
        return None

    for open_idx in reversed(open_indices):
        if open_idx == 0:
            continue

        name_idx = open_idx - 1
        if chunk[name_idx].text == "~" and name_idx > 0 and is_identifier(chunk[name_idx - 1].text):
            name_idx -= 1
        name_token = chunk[name_idx]
        name = name_token.text

        if not is_identifier(name):
            continue
        if name in FUNCTION_DISALLOWED_NAMES:
            continue
        if name in KEYWORDS:
            continue

        close_idx = -1
        depth = 0
        for idx in range(open_idx, len(chunk)):
            if chunk[idx].text == "(":
                depth += 1
            elif chunk[idx].text == ")":
                depth -= 1
                if depth == 0:
                    close_idx = idx
                    break
        if close_idx < 0:
            continue

        if any(token.text in {"=", ","} for token in chunk[:name_idx] if token.text not in {"::"}):
            continue
        if any(token.text in {"->", "."} for token in chunk[:name_idx]):
            continue

        idx = close_idx + 1
        while idx < len(chunk) and chunk[idx].text in TRAILING_FUNCTION_QUALIFIERS:
            idx += 1
        if idx < len(chunk) and chunk[idx].text == "->":
            idx += 1
            while idx < len(chunk) and chunk[idx].text not in {"requires", "=", ":"}:
                idx += 1
        if idx < len(chunk) and chunk[idx].text == "requires":
            idx += 1
            while idx < len(chunk):
                idx += 1
        if idx < len(chunk) and chunk[idx].text == "=":
            if idx + 1 < len(chunk) and chunk[idx + 1].text in {"default", "delete"}:
                return name, name_token.line, open_idx, name_idx
            continue
        if idx < len(chunk) and chunk[idx].text == ":":
            return name, name_token.line, open_idx, name_idx
        if idx != len(chunk):
            continue
        return name, name_token.line, open_idx, name_idx

    return None


def check_type_name(chunk: list[Token], violations: list[str], file_path: pathlib.Path) -> None:
    if not chunk:
        return
    texts = [token.text for token in chunk]
    for keyword in ("class", "struct", "union"):
        last = -1
        for i, text in enumerate(texts):
            if text == keyword:
                last = i
        if last >= 0 and last + 1 < len(chunk) and is_identifier(chunk[last + 1].text):
            name = chunk[last + 1].text
            if not is_pascal_case(name):
                violations.append(
                    f"{file_path}:{chunk[last + 1].line}: type should be PascalCase: {name}"
                )
            return

    last_enum = -1
    for i, text in enumerate(texts):
        if text == "enum":
            last_enum = i
    if last_enum >= 0:
        j = last_enum + 1
        if j < len(chunk) and chunk[j].text in {"class", "struct"}:
            j += 1
        if j < len(chunk) and is_identifier(chunk[j].text):
            name = chunk[j].text
            if not is_pascal_case(name):
                violations.append(f"{file_path}:{chunk[j].line}: type should be PascalCase: {name}")


def check_alias_name(chunk: list[Token], violations: list[str], file_path: pathlib.Path) -> None:
    for i, token in enumerate(chunk):
        if token.text == "using" and i + 2 < len(chunk) and is_identifier(chunk[i + 1].text):
            if chunk[i + 2].text == "=":
                name = chunk[i + 1].text
                if not is_pascal_case(name):
                    violations.append(f"{file_path}:{chunk[i + 1].line}: alias should be PascalCase: {name}")
                return
        if token.text == "typedef":
            for j in range(len(chunk) - 1, i, -1):
                if is_identifier(chunk[j].text):
                    name = chunk[j].text
                    if not is_pascal_case(name):
                        violations.append(f"{file_path}:{chunk[j].line}: alias should be PascalCase: {name}")
                    return


def check_constant_names(chunk: list[Token], violations: list[str], file_path: pathlib.Path) -> None:
    texts = [token.text for token in chunk]
    has_const_keyword = "constexpr" in texts or "constinit" in texts or "static" in texts
    if not has_const_keyword:
        return
    if "(" in texts and ")" in texts and "static_assert" not in texts:
        if "operator" in texts:
            return
        function_like = find_function_candidate(chunk)
        if function_like is not None:
            return

    for i, token in enumerate(chunk):
        if not is_identifier(token.text):
            continue
        if token.text in KEYWORDS:
            continue
        prev_text = chunk[i - 1].text if i > 0 else ""
        if prev_text == "::":
            continue
        next_text = chunk[i + 1].text if i + 1 < len(chunk) else ""
        if next_text not in {"=", ";", ",", "[", "{"}:
            continue

        name = token.text
        if name.startswith("k") and len(name) > 1 and name[1].isupper():
            violations.append(f"{file_path}:{token.line}: constant should not use k-prefix: {name}")
        elif not is_pascal_case(name):
            violations.append(f"{file_path}:{token.line}: constant should be PascalCase: {name}")


def check_function_name(
    chunk: list[Token],
    file_path: pathlib.Path,
    scope_stack: list[Scope],
    violations: list[str],
) -> bool:
    candidate = find_function_candidate(chunk)
    if candidate is None:
        return False

    name, line, open_idx, name_idx = candidate
    if name == "operator":
        return True

    if open_idx > 0 and chunk[open_idx - 1].text == "~":
        return True

    top_scope = scope_stack[-1]
    is_member_in_class = top_scope.kind in {"class", "struct", "union"}
    if is_member_in_class and top_scope.name == name:
        return True

    for idx in range(1, open_idx):
        if chunk[idx - 1].text == "::" and chunk[idx].text == name and idx > 1 and is_identifier(chunk[idx - 2].text):
            if chunk[idx - 2].text == name:
                return True

    has_scope_resolution = name_idx > 0 and chunk[name_idx - 1].text == "::"
    is_file_local = file_path.suffix in {".cpp", ".cc", ".cxx"} and (
        any(token.text == "static" for token in chunk[:open_idx])
        or any(scope.kind == "namespace" and scope.anonymous for scope in scope_stack)
    )
    allow_snake = not has_scope_resolution and not is_member_in_class and is_file_local

    if is_lower_camel_case(name):
        return True
    if allow_snake and is_lower_snake_case(name):
        return True
    violations.append(f"{file_path}:{line}: function should be lowerCamelCase: {name}")
    return True


def analyze_file(file_path: pathlib.Path) -> list[str]:
    source = file_path.read_text(encoding="utf-8")
    cleaned = strip_comments_strings_and_directives(source)
    tokens = tokenize(cleaned)

    violations: list[str] = []
    scope_stack: list[Scope] = [Scope("global")]
    chunk: list[Token] = []
    paren_depth = 0

    for token in tokens:
        if token.text == "(":
            paren_depth += 1
            chunk.append(token)
            continue
        if token.text == ")":
            paren_depth = max(0, paren_depth - 1)
            chunk.append(token)
            continue

        if token.text == "{" and paren_depth == 0:
            is_function_context = any(scope.kind == "function" for scope in scope_stack)
            if not is_function_context:
                check_type_name(chunk, violations, file_path)
                handled_as_function = check_function_name(chunk, file_path, scope_stack, violations)
                if not handled_as_function:
                    check_alias_name(chunk, violations, file_path)
                    check_constant_names(chunk, violations, file_path)
                scope_stack.append(Scope("function") if handled_as_function else classify_scope_open(chunk))
            else:
                scope_stack.append(Scope("block"))
            chunk = []
            continue

        if token.text == ";" and paren_depth == 0:
            if not any(scope.kind == "function" for scope in scope_stack):
                check_type_name(chunk, violations, file_path)
                handled_as_function = check_function_name(chunk, file_path, scope_stack, violations)
                if not handled_as_function:
                    check_alias_name(chunk, violations, file_path)
                    check_constant_names(chunk, violations, file_path)
            chunk = []
            continue

        if token.text == "}" and paren_depth == 0:
            if len(scope_stack) > 1:
                scope_stack.pop()
            chunk = []
            continue

        chunk.append(token)

    return violations


def collect_files(root_dir: pathlib.Path) -> list[pathlib.Path]:
    files: list[pathlib.Path] = []
    for scan_dir in SCAN_DIRS:
        directory = root_dir / scan_dir
        if not directory.is_dir():
            continue
        try:
            rg_cmd = ["rg", "--files", scan_dir]
            for pattern in SCAN_GLOBS:
                rg_cmd.extend(["-g", pattern])
            proc = subprocess.run(
                rg_cmd,
                cwd=root_dir,
                stdout=subprocess.PIPE,
                stderr=subprocess.DEVNULL,
                text=True,
                check=True,
            )
            for rel_path in proc.stdout.splitlines():
                files.append((root_dir / rel_path).resolve())
        except (FileNotFoundError, subprocess.CalledProcessError):
            for pattern in SCAN_GLOBS:
                files.extend(path.resolve() for path in directory.rglob(pattern))
    return sorted(set(files))


def is_scanned_path(file_path: pathlib.Path, root_dir: pathlib.Path) -> bool:
    try:
        relative = file_path.resolve().relative_to(root_dir.resolve())
    except ValueError:
        return False
    return bool(relative.parts) and relative.parts[0] in SCAN_DIRS and file_path.suffix in SCANNED_EXTENSIONS


def resolve_compile_commands_path(root_dir: pathlib.Path, explicit_path: str | None) -> pathlib.Path | None:
    if explicit_path:
        path = pathlib.Path(explicit_path)
        if not path.is_absolute():
            cwd_relative = path.resolve()
            if cwd_relative.is_file():
                return cwd_relative
            path = (root_dir / path).resolve()
        else:
            path = path.resolve()
        if not path.is_file():
            raise RuntimeError(f"compile commands file not found: {path}")
        return path

    candidates = (
        root_dir / "compile_commands.json",
        root_dir / "build-debug" / "compile_commands.json",
        root_dir / "build-release" / "compile_commands.json",
    )
    for candidate in candidates:
        if candidate.is_file():
            return candidate.resolve()
    return None


def parse_compile_command_entry(raw_entry: dict[str, Any], db_path: pathlib.Path) -> CompileCommand:
    if "directory" not in raw_entry or "file" not in raw_entry:
        raise RuntimeError(f"invalid compile command entry in {db_path}")

    directory = pathlib.Path(raw_entry["directory"])
    if not directory.is_absolute():
        directory = (db_path.parent / directory).resolve()
    else:
        directory = directory.resolve()

    source_file = pathlib.Path(raw_entry["file"])
    if not source_file.is_absolute():
        source_file = (directory / source_file).resolve()
    else:
        source_file = source_file.resolve()

    arguments: list[str] | None = None
    if isinstance(raw_entry.get("arguments"), list):
        arguments = [str(value) for value in raw_entry["arguments"]]
    elif isinstance(raw_entry.get("command"), str):
        arguments = shlex.split(raw_entry["command"])
    if not arguments:
        raise RuntimeError(f"missing command arguments for compile command entry: {source_file}")

    return CompileCommand(directory=directory, file=source_file, arguments=arguments)


def load_compile_commands(db_path: pathlib.Path) -> list[CompileCommand]:
    try:
        raw = json.loads(db_path.read_text(encoding="utf-8"))
    except json.JSONDecodeError as exc:
        raise RuntimeError(f"failed to parse compile commands JSON ({db_path}): {exc}") from exc

    if not isinstance(raw, list):
        raise RuntimeError(f"compile commands file must be a JSON array: {db_path}")

    commands: list[CompileCommand] = []
    for entry in raw:
        if isinstance(entry, dict):
            commands.append(parse_compile_command_entry(entry, db_path))
    return commands


def compiler_program_info(arguments: list[str]) -> tuple[str, int]:
    if not arguments:
        return "", -1
    first = pathlib.Path(arguments[0]).name
    if first in {"ccache", "sccache"} and len(arguments) > 1:
        return pathlib.Path(arguments[1]).name, 1
    return first, 0


def build_ast_dump_command(entry: CompileCommand) -> list[str] | None:
    compiler_name, compiler_index = compiler_program_info(entry.arguments)
    if "clang" not in compiler_name:
        return None

    options_with_value = {
        "-o",
        "-MF",
        "-MT",
        "-MQ",
        "-MJ",
        "-c",
        "--compile",
        "-Wp,-MD,",
    }
    filtered: list[str] = []
    skip_next = False
    source_file = entry.file.resolve()

    for index, argument in enumerate(entry.arguments):
        if skip_next:
            skip_next = False
            continue

        if index == compiler_index:
            filtered.append(argument)
            continue
        if compiler_index > 0 and index < compiler_index:
            filtered.append(argument)
            continue

        if argument in {"-c", "--compile"}:
            continue
        if argument in options_with_value:
            skip_next = True
            continue
        if argument.startswith("-o") and len(argument) > 2:
            continue
        if argument.startswith("-MF") and len(argument) > 3:
            continue
        if argument.startswith("-MT") and len(argument) > 3:
            continue
        if argument.startswith("-MQ") and len(argument) > 3:
            continue
        if argument.startswith("-MJ") and len(argument) > 3:
            continue

        if not argument.startswith("-"):
            candidate = pathlib.Path(argument)
            if not candidate.is_absolute():
                candidate = (entry.directory / candidate).resolve()
            else:
                candidate = candidate.resolve()
            if candidate == source_file:
                continue

        filtered.append(argument)

    filtered.extend(
        [
            "-Wno-pragma-once-outside-header",
            "-fsyntax-only",
            "-Xclang",
            "-ast-dump=json",
            str(source_file),
        ]
    )
    return filtered


def iter_ast_nodes(
    node: Any,
    ancestors: tuple[dict[str, Any], ...] = (),
):
    if not isinstance(node, dict):
        return

    yield node, ancestors
    children = node.get("inner")
    if not isinstance(children, list):
        return

    next_ancestors = ancestors + (node,)
    for child in children:
        yield from iter_ast_nodes(child, next_ancestors)


def resolve_location_path(raw_path: str, cwd: pathlib.Path) -> pathlib.Path:
    path = pathlib.Path(raw_path)
    if not path.is_absolute():
        return (cwd / path).resolve()
    return path.resolve()


def extract_direct_file_path(node: dict[str, Any], cwd: pathlib.Path) -> pathlib.Path | None:
    loc = node.get("loc")
    range_begin = node.get("range", {}).get("begin", {})

    for candidate in (loc, range_begin):
        if isinstance(candidate, dict):
            raw_file = candidate.get("file")
            if isinstance(raw_file, str):
                return resolve_location_path(raw_file, cwd)
    return None


def extract_include_chain_files(node: dict[str, Any], cwd: pathlib.Path) -> list[pathlib.Path]:
    files: list[pathlib.Path] = []

    def collect_from_location(location: Any) -> None:
        current = location
        while isinstance(current, dict):
            included_from = current.get("includedFrom")
            if not isinstance(included_from, dict):
                break
            raw_file = included_from.get("file")
            if isinstance(raw_file, str):
                files.append(resolve_location_path(raw_file, cwd))
            current = included_from

    collect_from_location(node.get("loc"))
    collect_from_location(node.get("range", {}).get("begin", {}))

    ordered_unique: list[pathlib.Path] = []
    seen: set[pathlib.Path] = set()
    for file_path in files:
        resolved = file_path.resolve()
        if resolved in seen:
            continue
        seen.add(resolved)
        ordered_unique.append(resolved)
    return ordered_unique


def extract_location_line(node: dict[str, Any]) -> int | None:
    loc = node.get("loc")
    if isinstance(loc, dict) and isinstance(loc.get("line"), int):
        return loc["line"]
    range_begin = node.get("range", {}).get("begin", {})
    if isinstance(range_begin, dict) and isinstance(range_begin.get("line"), int):
        return range_begin["line"]
    return None


def resolve_previous_decl(node: dict[str, Any], node_index: dict[str, dict[str, Any]]) -> dict[str, Any] | None:
    previous = node.get("previousDecl")
    if not isinstance(previous, dict):
        return None
    previous_id = previous.get("id")
    if not isinstance(previous_id, str):
        return None
    return node_index.get(previous_id)


def parse_include_dirs(arguments: list[str], cwd: pathlib.Path) -> list[pathlib.Path]:
    include_dirs: list[pathlib.Path] = []
    idx = 0
    while idx < len(arguments):
        arg = arguments[idx]
        value: str | None = None
        if arg in {"-I", "-isystem", "-iquote"}:
            if idx + 1 < len(arguments):
                value = arguments[idx + 1]
                idx += 1
        elif arg.startswith("-I") and len(arg) > 2:
            value = arg[2:]
        elif arg.startswith("-isystem") and len(arg) > len("-isystem"):
            value = arg[len("-isystem") :]
        elif arg.startswith("-iquote") and len(arg) > len("-iquote"):
            value = arg[len("-iquote") :]

        if value:
            path = pathlib.Path(value)
            if not path.is_absolute():
                path = (cwd / path).resolve()
            else:
                path = path.resolve()
            include_dirs.append(path)
        idx += 1

    ordered_unique: list[pathlib.Path] = []
    seen: set[pathlib.Path] = set()
    for include_dir in include_dirs:
        if include_dir in seen:
            continue
        seen.add(include_dir)
        ordered_unique.append(include_dir)
    return ordered_unique


def resolve_include_target(
    target: str,
    quoted_include: bool,
    includer: pathlib.Path,
    include_dirs: list[pathlib.Path],
) -> pathlib.Path | None:
    target_path = pathlib.Path(target)
    if target_path.is_absolute() and target_path.is_file():
        return target_path.resolve()

    search_roots: list[pathlib.Path] = []
    if quoted_include:
        search_roots.append(includer.parent)
    search_roots.extend(include_dirs)
    for root in search_roots:
        candidate = (root / target_path).resolve()
        if candidate.is_file():
            return candidate
    return None


def parse_includes_for_file(
    file_path: pathlib.Path,
    include_dirs: list[pathlib.Path],
    include_cache: dict[pathlib.Path, list[pathlib.Path]],
) -> list[pathlib.Path]:
    resolved_file = file_path.resolve()
    if resolved_file in include_cache:
        return include_cache[resolved_file]

    includes: list[pathlib.Path] = []
    if not resolved_file.is_file():
        include_cache[resolved_file] = includes
        return includes

    include_regex = re.compile(r'^\s*#\s*include\s*([<"])\s*([^">]+)\s*[>"]')
    for line in resolved_file.read_text(encoding="utf-8", errors="replace").splitlines():
        match = include_regex.match(line)
        if not match:
            continue
        delimiter = match.group(1)
        target = match.group(2)
        include_path = resolve_include_target(target, delimiter == '"', resolved_file, include_dirs)
        if include_path is not None:
            includes.append(include_path)

    include_cache[resolved_file] = includes
    return includes


def line_contains_identifier(
    file_path: pathlib.Path,
    line: int,
    identifier: str,
    line_cache: dict[pathlib.Path, list[str]],
) -> bool:
    resolved_file = file_path.resolve()
    lines = line_cache.get(resolved_file)
    if lines is None:
        if not resolved_file.is_file():
            line_cache[resolved_file] = []
            return False
        source = resolved_file.read_text(encoding="utf-8", errors="replace")
        # Match against comment-stripped lines so identifier mentions in comments do not
        # influence header attribution.
        lines = strip_comments_strings_and_directives(source).splitlines()
        line_cache[resolved_file] = lines
    if line <= 0 or line > len(lines):
        return False
    return bool(re.search(rf"\b{re.escape(identifier)}\b", lines[line - 1]))


def infer_originating_header_file(
    node: dict[str, Any],
    command: CompileCommand,
    include_dirs: list[pathlib.Path],
    scanned_files: set[pathlib.Path],
    include_cache: dict[pathlib.Path, list[pathlib.Path]],
    line_cache: dict[pathlib.Path, list[str]],
    name: str,
    line: int,
) -> pathlib.Path | None:
    seed_files = extract_include_chain_files(node, command.directory)
    if not seed_files:
        seed_files = [command.file.resolve()]

    queue: collections.deque[tuple[pathlib.Path, int]] = collections.deque()
    visited: set[pathlib.Path] = set()
    for seed in seed_files:
        resolved_seed = seed.resolve()
        queue.append((resolved_seed, 0))
        visited.add(resolved_seed)

    candidates: list[tuple[int, pathlib.Path]] = []
    while queue:
        current_file, depth = queue.popleft()
        if current_file in scanned_files and line_contains_identifier(current_file, line, name, line_cache):
            candidates.append((depth, current_file))
        if depth >= MAX_INCLUDE_SEARCH_DEPTH:
            continue
        for included in parse_includes_for_file(current_file, include_dirs, include_cache):
            resolved_include = included.resolve()
            if resolved_include in visited:
                continue
            visited.add(resolved_include)
            queue.append((resolved_include, depth + 1))

    if not candidates:
        return None

    header_candidates = [(depth, path) for depth, path in candidates if path.suffix in HEADER_EXTENSIONS]
    prioritized = header_candidates if header_candidates else candidates
    best_depth = min(depth for depth, _ in prioritized)
    for depth, path in prioritized:
        if depth == best_depth:
            return path
    return None


def has_ancestor_kind(ancestors: tuple[dict[str, Any], ...], kinds: set[str]) -> bool:
    return any(ancestor.get("kind") in kinds for ancestor in ancestors)


def has_anonymous_namespace(ancestors: tuple[dict[str, Any], ...]) -> bool:
    for ancestor in ancestors:
        if ancestor.get("kind") == "NamespaceDecl" and not ancestor.get("name"):
            return True
    return False


def add_violation(
    violations: set[str],
    file_path: pathlib.Path,
    line: int,
    message: str,
    name: str,
) -> None:
    violations.add(f"{file_path}:{line}: {message}: {name}")


def run_ast_validation(
    root_dir: pathlib.Path,
    files: list[pathlib.Path],
    compile_commands_path: pathlib.Path | None,
) -> tuple[set[str], list[str]]:
    notes: list[str] = []
    if compile_commands_path is None:
        notes.append("AST validation skipped: compile_commands.json not found.")
        return set(), notes

    commands = load_compile_commands(compile_commands_path)
    target_source_files = {
        command.file.resolve()
        for command in commands
        if command.file.suffix in SOURCE_EXTENSIONS and is_scanned_path(command.file, root_dir)
    }
    if not target_source_files:
        notes.append("AST validation skipped: no compile commands for scanned source files.")
        return set(), notes

    scanned_files = {file_path.resolve() for file_path in files}
    violations: set[str] = set()
    seen_decls: set[tuple[str, pathlib.Path, int, str]] = set()

    skipped_non_clang = 0
    processed_sources = 0
    for command in commands:
        source_file = command.file.resolve()
        if source_file not in target_source_files:
            continue

        ast_cmd = build_ast_dump_command(command)
        if ast_cmd is None:
            skipped_non_clang += 1
            continue

        process = subprocess.run(
            ast_cmd,
            cwd=command.directory,
            stdout=subprocess.PIPE,
            stderr=subprocess.PIPE,
            text=True,
            check=False,
        )
        if process.returncode != 0:
            raise RuntimeError(
                f"AST validation command failed for {source_file}:\n{process.stderr.strip()}"
            )
        try:
            ast_root = json.loads(process.stdout)
        except json.JSONDecodeError as exc:
            raise RuntimeError(f"failed to parse clang AST JSON for {source_file}: {exc}") from exc

        ast_nodes = list(iter_ast_nodes(ast_root))
        node_index: dict[str, dict[str, Any]] = {}
        for ast_node, _ in ast_nodes:
            node_id = ast_node.get("id")
            if isinstance(node_id, str):
                node_index[node_id] = ast_node

        include_dirs = parse_include_dirs(command.arguments, command.directory)
        include_cache: dict[pathlib.Path, list[pathlib.Path]] = {}
        line_cache: dict[pathlib.Path, list[str]] = {}

        processed_sources += 1
        for node, ancestors in ast_nodes:
            kind = node.get("kind")
            if kind not in {
                "FunctionDecl",
                "CXXMethodDecl",
                "VarDecl",
                "TypeAliasDecl",
                "TypedefDecl",
                "CXXRecordDecl",
                "EnumDecl",
            }:
                continue
            if node.get("isImplicit"):
                continue

            name = node.get("name")
            if not isinstance(name, str) or not is_identifier(name):
                continue

            file_path = extract_direct_file_path(node, command.directory)
            line = extract_location_line(node)

            previous_decl = resolve_previous_decl(node, node_index)
            while (file_path is None or line is None) and previous_decl is not None:
                if file_path is None:
                    file_path = extract_direct_file_path(previous_decl, command.directory)
                if line is None:
                    line = extract_location_line(previous_decl)
                previous_decl = resolve_previous_decl(previous_decl, node_index)

            if file_path is None and line is not None:
                file_path = infer_originating_header_file(
                    node=node,
                    command=command,
                    include_dirs=include_dirs,
                    scanned_files=scanned_files,
                    include_cache=include_cache,
                    line_cache=line_cache,
                    name=name,
                    line=line,
                )

            if file_path is None or line is None:
                continue
            if file_path.resolve() not in scanned_files:
                continue
            if not is_scanned_path(file_path, root_dir):
                continue

            inside_function = has_ancestor_kind(
                ancestors,
                {"FunctionDecl", "CXXMethodDecl", "CXXConstructorDecl", "CXXDestructorDecl", "LambdaExpr"},
            )
            if inside_function:
                continue

            decl_key = (str(kind), file_path.resolve(), line, name)
            if decl_key in seen_decls:
                continue
            seen_decls.add(decl_key)

            if kind in {"CXXRecordDecl", "EnumDecl"}:
                if not is_pascal_case(name):
                    add_violation(violations, file_path, line, "type should be PascalCase", name)
                continue

            if kind in {"TypeAliasDecl", "TypedefDecl"}:
                if not is_pascal_case(name):
                    add_violation(violations, file_path, line, "alias should be PascalCase", name)
                continue

            if kind == "VarDecl":
                is_constant = bool(node.get("constexpr")) or bool(node.get("constinit")) or node.get("storageClass") == "static"
                if not is_constant:
                    continue
                if name.startswith("k") and len(name) > 1 and name[1].isupper():
                    add_violation(violations, file_path, line, "constant should not use k-prefix", name)
                elif not is_pascal_case(name):
                    add_violation(violations, file_path, line, "constant should be PascalCase", name)
                continue

            if kind in {"FunctionDecl", "CXXMethodDecl"}:
                if name.startswith("operator"):
                    continue
                is_method = kind == "CXXMethodDecl"
                is_file_local_function = (
                    file_path.suffix in SOURCE_EXTENSIONS
                    and not is_method
                    and (node.get("storageClass") == "static" or has_anonymous_namespace(ancestors))
                )
                if is_lower_camel_case(name):
                    continue
                if is_file_local_function and is_lower_snake_case(name):
                    continue
                add_violation(violations, file_path, line, "function should be lowerCamelCase", name)

    if processed_sources == 0:
        notes.append("AST validation skipped: no clang compile commands for scanned source files.")
    elif skipped_non_clang > 0:
        notes.append(f"AST validation skipped {skipped_non_clang} non-clang compile command entries.")
    return violations, notes


def main() -> int:
    parser = argparse.ArgumentParser(description="PrimeFrame naming policy checker.")
    parser.add_argument("root_dir", nargs="?", default=".", help="Repository root directory")
    parser.add_argument("--ast", action="store_true", help="Run optional compile-commands-aware AST checks")
    parser.add_argument("--ast-only", action="store_true", help="Run only AST checks (skip parser checks)")
    parser.add_argument(
        "--compile-commands",
        default=None,
        help="Path to compile_commands.json (default: auto-discover in root/build-debug/build-release)",
    )
    args = parser.parse_args()

    root_dir = pathlib.Path(args.root_dir).resolve()
    if not root_dir.is_dir():
        print(f"error: root directory not found: {root_dir}", file=sys.stderr)
        return 2

    files = collect_files(root_dir)
    if not files:
        print("Naming check skipped: no source files under include/src/examples/benchmarks.")
        return 0

    if args.ast_only:
        args.ast = True

    violations: list[str] = []
    if not args.ast_only:
        for file_path in files:
            violations.extend(analyze_file(file_path))

    ast_notes: list[str] = []
    if args.ast:
        ast_compile_commands = resolve_compile_commands_path(root_dir, args.compile_commands)
        ast_violations, ast_notes = run_ast_validation(root_dir, files, ast_compile_commands)
        violations.extend(sorted(ast_violations))

    if violations:
        print("Naming policy violations found:")
        for violation in sorted(set(violations)):
            print(violation)
        return 1

    for note in ast_notes:
        print(note)
    print("Naming policy check passed.")
    return 0


if __name__ == "__main__":
    sys.exit(main())
