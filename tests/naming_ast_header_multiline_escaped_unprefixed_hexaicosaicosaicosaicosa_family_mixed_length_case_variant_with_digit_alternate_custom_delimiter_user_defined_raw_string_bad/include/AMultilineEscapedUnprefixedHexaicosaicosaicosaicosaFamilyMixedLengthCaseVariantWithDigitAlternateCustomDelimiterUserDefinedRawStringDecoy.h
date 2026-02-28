#pragma once

#include <cstddef>

constexpr std::size_t operator"" _tag(const char* text, std::size_t size) {
  (void)text;
  return size;
}

static constexpr auto DecoyFamilyAlphaCaseLowerDigitShort = R"a1(\x74\x61\x67 marker in escaped plain
multiline hexaicosaicosaicosaicosa-family mixed-length case-variant-with-digit raw literal)a1"_tag;
static constexpr auto DecoyFamilyAlphaCaseUpperDigitMedium = R"TAG1MIX(\x74\x61\x67 marker in escaped plain
multiline hexaicosaicosaicosaicosa-family mixed-length case-variant-with-digit raw literal)TAG1MIX"_tag;
static constexpr auto DecoyFamilyAlphaCaseMixedDigitLong = R"Tag1LengthMix(\u0074\u0061\u0067 marker in escaped plain
multiline hexaicosaicosaicosaicosa-family mixed-length case-variant-with-digit raw literal)Tag1LengthMix"_tag;

static constexpr auto DecoyFamilyBetaCaseLowerDigitShort = R"b2(\x74\x61\x67 marker in escaped plain
multiline hexaicosaicosaicosaicosa-family mixed-length case-variant-with-digit raw literal)b2"_tag;
static constexpr auto DecoyFamilyBetaCaseUpperDigitMedium = R"BETA2(\x74\x61\x67 marker in escaped plain
multiline hexaicosaicosaicosaicosa-family mixed-length case-variant-with-digit raw literal)BETA2"_tag;
static constexpr auto DecoyFamilyBetaCaseMixedDigitLong = R"Be2LongerMix(\u0074\u0061\u0067 marker in escaped plain
multiline hexaicosaicosaicosaicosa-family mixed-length case-variant-with-digit raw literal)Be2LongerMix"_tag;

static constexpr auto DecoyFamilyGammaCaseLowerDigitShort = R"c3(\x74\x61\x67 marker in escaped plain
multiline hexaicosaicosaicosaicosa-family mixed-length case-variant-with-digit raw literal)c3"_tag;
static constexpr auto DecoyFamilyGammaCaseUpperDigitMedium = R"GAMMA3(\x74\x61\x67 marker in escaped plain
multiline hexaicosaicosaicosaicosa-family mixed-length case-variant-with-digit raw literal)GAMMA3"_tag;
static constexpr auto DecoyFamilyGammaCaseMixedDigitLong = R"Ga3LongestMix(\u0074\u0061\u0067 marker in escaped plain
multiline hexaicosaicosaicosaicosa-family mixed-length case-variant-with-digit raw literal)Ga3LongestMix"_tag;

static constexpr auto DecoyFamilyDeltaCaseLowerDigitShort = R"d4(\x74\x61\x67 marker in escaped plain
multiline hexaicosaicosaicosaicosa-family mixed-length case-variant-with-digit raw literal)d4"_tag;
static constexpr auto DecoyFamilyDeltaCaseUpperDigitMedium = R"DELTA4(\x74\x61\x67 marker in escaped plain
multiline hexaicosaicosaicosaicosa-family mixed-length case-variant-with-digit raw literal)DELTA4"_tag;
static constexpr auto DecoyFamilyDeltaCaseMixedDigitLong = R"De4LongestMix(\u0074\u0061\u0067 marker in escaped plain
multiline hexaicosaicosaicosaicosa-family mixed-length case-variant-with-digit raw literal)De4LongestMix"_tag;

static constexpr auto DecoyFamilyEpsilonCaseLowerDigitShort = R"e5(\x74\x61\x67 marker in escaped plain
multiline hexaicosaicosaicosaicosa-family mixed-length case-variant-with-digit raw literal)e5"_tag;
static constexpr auto DecoyFamilyEpsilonCaseUpperDigitMedium = R"EPSILON5(\x74\x61\x67 marker in escaped plain
multiline hexaicosaicosaicosaicosa-family mixed-length case-variant-with-digit raw literal)EPSILON5"_tag;
static constexpr auto DecoyFamilyEpsilonCaseMixedDigitLong = R"Ep5LongestMix(\u0074\u0061\u0067 marker in escaped plain
multiline hexaicosaicosaicosaicosa-family mixed-length case-variant-with-digit raw literal)Ep5LongestMix"_tag;

static constexpr auto DecoyFamilyZetaCaseLowerDigitShort = R"f6(\x74\x61\x67 marker in escaped plain
multiline hexaicosaicosaicosaicosa-family mixed-length case-variant-with-digit raw literal)f6"_tag;
static constexpr auto DecoyFamilyZetaCaseUpperDigitMedium = R"ZETA6(\x74\x61\x67 marker in escaped plain
multiline hexaicosaicosaicosaicosa-family mixed-length case-variant-with-digit raw literal)ZETA6"_tag;
static constexpr auto DecoyFamilyZetaCaseMixedDigitLong = R"Ze6LongestMix(\u0074\u0061\u0067 marker in escaped plain
multiline hexaicosaicosaicosaicosa-family mixed-length case-variant-with-digit raw literal)Ze6LongestMix"_tag;

static constexpr auto DecoyFamilyEtaCaseLowerDigitShort = R"g7(\x74\x61\x67 marker in escaped plain
multiline hexaicosaicosaicosaicosa-family mixed-length case-variant-with-digit raw literal)g7"_tag;
static constexpr auto DecoyFamilyEtaCaseUpperDigitMedium = R"ETA7(\x74\x61\x67 marker in escaped plain
multiline hexaicosaicosaicosaicosa-family mixed-length case-variant-with-digit raw literal)ETA7"_tag;
static constexpr auto DecoyFamilyEtaCaseMixedDigitLong = R"Et7LongestMix(\u0074\u0061\u0067 marker in escaped plain
multiline hexaicosaicosaicosaicosa-family mixed-length case-variant-with-digit raw literal)Et7LongestMix"_tag;

static constexpr auto DecoyFamilyThetaCaseLowerDigitShort = R"h8(\x74\x61\x67 marker in escaped plain
multiline hexaicosaicosaicosaicosa-family mixed-length case-variant-with-digit raw literal)h8"_tag;
static constexpr auto DecoyFamilyThetaCaseUpperDigitMedium = R"THETA8(\x74\x61\x67 marker in escaped plain
multiline hexaicosaicosaicosaicosa-family mixed-length case-variant-with-digit raw literal)THETA8"_tag;
static constexpr auto DecoyFamilyThetaCaseMixedDigitLong = R"Th8LongestMix(\u0074\u0061\u0067 marker in escaped plain
multiline hexaicosaicosaicosaicosa-family mixed-length case-variant-with-digit raw literal)Th8LongestMix"_tag;

static constexpr auto DecoyFamilyIotaCaseLowerDigitShort = R"i9(\x74\x61\x67 marker in escaped plain
multiline hexaicosaicosaicosaicosa-family mixed-length case-variant-with-digit raw literal)i9"_tag;
static constexpr auto DecoyFamilyIotaCaseUpperDigitMedium = R"IOTA9(\x74\x61\x67 marker in escaped plain
multiline hexaicosaicosaicosaicosa-family mixed-length case-variant-with-digit raw literal)IOTA9"_tag;
static constexpr auto DecoyFamilyIotaCaseMixedDigitLong = R"Io9LongestMix(\u0074\u0061\u0067 marker in escaped plain
multiline hexaicosaicosaicosaicosa-family mixed-length case-variant-with-digit raw literal)Io9LongestMix"_tag;

static constexpr auto DecoyFamilyKappaCaseLowerDigitShort = R"j10(\x74\x61\x67 marker in escaped plain
multiline hexaicosaicosaicosaicosa-family mixed-length case-variant-with-digit raw literal)j10"_tag;
static constexpr auto DecoyFamilyKappaCaseUpperDigitMedium = R"KAPPA10(\x74\x61\x67 marker in escaped plain
multiline hexaicosaicosaicosaicosa-family mixed-length case-variant-with-digit raw literal)KAPPA10"_tag;
static constexpr auto DecoyFamilyKappaCaseMixedDigitLong = R"Ka10LongestMix(\u0074\u0061\u0067 marker in escaped plain
multiline hexaicosaicosaicosaicosa-family mixed-length case-variant-with-digit raw literal)Ka10LongestMix"_tag;

static constexpr auto DecoyFamilyLambdaCaseLowerDigitShort = R"k11(\x74\x61\x67 marker in escaped plain
multiline hexaicosaicosaicosaicosa-family mixed-length case-variant-with-digit raw literal)k11"_tag;
static constexpr auto DecoyFamilyLambdaCaseUpperDigitMedium = R"LAMBDA11(\x74\x61\x67 marker in escaped plain
multiline hexaicosaicosaicosaicosa-family mixed-length case-variant-with-digit raw literal)LAMBDA11"_tag;
static constexpr auto DecoyFamilyLambdaCaseMixedDigitLong = R"La11LongestMix(\u0074\u0061\u0067 marker in escaped plain
multiline hexaicosaicosaicosaicosa-family mixed-length case-variant-with-digit raw literal)La11LongestMix"_tag;

static constexpr auto DecoyFamilyMuCaseLowerDigitShort = R"l12(\x74\x61\x67 marker in escaped plain
multiline hexaicosaicosaicosaicosa-family mixed-length case-variant-with-digit raw literal)l12"_tag;
static constexpr auto DecoyFamilyMuCaseUpperDigitMedium = R"MU12(\x74\x61\x67 marker in escaped plain
multiline hexaicosaicosaicosaicosa-family mixed-length case-variant-with-digit raw literal)MU12"_tag;
static constexpr auto DecoyFamilyMuCaseMixedDigitLong = R"Mu12LongestMix(\u0074\u0061\u0067 marker in escaped plain
multiline hexaicosaicosaicosaicosa-family mixed-length case-variant-with-digit raw literal)Mu12LongestMix"_tag;

static constexpr auto DecoyFamilyNuCaseLowerDigitShort = R"m13(\x74\x61\x67 marker in escaped plain
multiline hexaicosaicosaicosaicosa-family mixed-length case-variant-with-digit raw literal)m13"_tag;
static constexpr auto DecoyFamilyNuCaseUpperDigitMedium = R"NU13(\x74\x61\x67 marker in escaped plain
multiline hexaicosaicosaicosaicosa-family mixed-length case-variant-with-digit raw literal)NU13"_tag;
static constexpr auto DecoyFamilyNuCaseMixedDigitLong = R"Nu13LongestMix(\u0074\u0061\u0067 marker in escaped plain
multiline hexaicosaicosaicosaicosa-family mixed-length case-variant-with-digit raw literal)Nu13LongestMix"_tag;

static constexpr auto DecoyFamilyXiCaseLowerDigitShort = R"n14(\x74\x61\x67 marker in escaped plain
multiline hexaicosaicosaicosaicosa-family mixed-length case-variant-with-digit raw literal)n14"_tag;
static constexpr auto DecoyFamilyXiCaseUpperDigitMedium = R"XI14(\x74\x61\x67 marker in escaped plain
multiline hexaicosaicosaicosaicosa-family mixed-length case-variant-with-digit raw literal)XI14"_tag;
static constexpr auto DecoyFamilyXiCaseMixedDigitLong = R"Xi14LongestMix(\u0074\u0061\u0067 marker in escaped plain
multiline hexaicosaicosaicosaicosa-family mixed-length case-variant-with-digit raw literal)Xi14LongestMix"_tag;

static constexpr auto DecoyFamilyOmicronCaseLowerDigitShort = R"o15(\x74\x61\x67 marker in escaped plain
multiline hexaicosaicosaicosaicosa-family mixed-length case-variant-with-digit raw literal)o15"_tag;
static constexpr auto DecoyFamilyOmicronCaseUpperDigitMedium = R"OMICRON15(\x74\x61\x67 marker in escaped plain
multiline hexaicosaicosaicosaicosa-family mixed-length case-variant-with-digit raw literal)OMICRON15"_tag;
static constexpr auto DecoyFamilyOmicronCaseMixedDigitLong = R"Om15LongestMix(\u0074\u0061\u0067 marker in escaped plain
multiline hexaicosaicosaicosaicosa-family mixed-length case-variant-with-digit raw literal)Om15LongestMix"_tag;

static constexpr auto DecoyFamilyPiCaseLowerDigitShort = R"p16(\x74\x61\x67 marker in escaped plain
multiline hexaicosaicosaicosaicosa-family mixed-length case-variant-with-digit raw literal)p16"_tag;
static constexpr auto DecoyFamilyPiCaseUpperDigitMedium = R"PI16(\x74\x61\x67 marker in escaped plain
multiline hexaicosaicosaicosaicosa-family mixed-length case-variant-with-digit raw literal)PI16"_tag;
static constexpr auto DecoyFamilyPiCaseMixedDigitLong = R"Pi16LongestMix(\u0074\u0061\u0067 marker in escaped plain
multiline hexaicosaicosaicosaicosa-family mixed-length case-variant-with-digit raw literal)Pi16LongestMix"_tag;

static constexpr auto DecoyFamilyRhoCaseLowerDigitShort = R"q17(\x74\x61\x67 marker in escaped plain
multiline hexaicosaicosaicosaicosa-family mixed-length case-variant-with-digit raw literal)q17"_tag;
static constexpr auto DecoyFamilyRhoCaseUpperDigitMedium = R"RHO17(\x74\x61\x67 marker in escaped plain
multiline hexaicosaicosaicosaicosa-family mixed-length case-variant-with-digit raw literal)RHO17"_tag;
static constexpr auto DecoyFamilyRhoCaseMixedDigitLong = R"Rh17LongestMix(\u0074\u0061\u0067 marker in escaped plain
multiline hexaicosaicosaicosaicosa-family mixed-length case-variant-with-digit raw literal)Rh17LongestMix"_tag;

static constexpr auto DecoyFamilySigmaCaseLowerDigitShort = R"r18(\x74\x61\x67 marker in escaped plain
multiline hexaicosaicosaicosaicosa-family mixed-length case-variant-with-digit raw literal)r18"_tag;
static constexpr auto DecoyFamilySigmaCaseUpperDigitMedium = R"SIGMA18(\x74\x61\x67 marker in escaped plain
multiline hexaicosaicosaicosaicosa-family mixed-length case-variant-with-digit raw literal)SIGMA18"_tag;
static constexpr auto DecoyFamilySigmaCaseMixedDigitLong = R"Si18LongestMix(\u0074\u0061\u0067 marker in escaped plain
multiline hexaicosaicosaicosaicosa-family mixed-length case-variant-with-digit raw literal)Si18LongestMix"_tag;

static constexpr auto DecoyFamilyTauCaseLowerDigitShort = R"s19(\x74\x61\x67 marker in escaped plain
multiline hexaicosaicosaicosaicosa-family mixed-length case-variant-with-digit raw literal)s19"_tag;
static constexpr auto DecoyFamilyTauCaseUpperDigitMedium = R"TAU19(\x74\x61\x67 marker in escaped plain
multiline hexaicosaicosaicosaicosa-family mixed-length case-variant-with-digit raw literal)TAU19"_tag;
static constexpr auto DecoyFamilyTauCaseMixedDigitLong = R"Ta19LongestMix(\u0074\u0061\u0067 marker in escaped plain
multiline hexaicosaicosaicosaicosa-family mixed-length case-variant-with-digit raw literal)Ta19LongestMix"_tag;

static constexpr auto DecoyFamilyUpsilonCaseLowerDigitShort = R"t20(\x74\x61\x67 marker in escaped plain
multiline hexaicosaicosaicosaicosa-family mixed-length case-variant-with-digit raw literal)t20"_tag;
static constexpr auto DecoyFamilyUpsilonCaseUpperDigitMedium = R"UPSILON20(\x74\x61\x67 marker in escaped plain
multiline hexaicosaicosaicosaicosa-family mixed-length case-variant-with-digit raw literal)UPSILON20"_tag;
static constexpr auto DecoyFamilyUpsilonCaseMixedDigitLong = R"Up20LongestMix(\u0074\u0061\u0067 marker in escaped plain
multiline hexaicosaicosaicosaicosa-family mixed-length case-variant-with-digit raw literal)Up20LongestMix"_tag;

static constexpr auto DecoyFamilyPhiCaseLowerDigitShort = R"u21(\x74\x61\x67 marker in escaped plain
multiline hexaicosaicosaicosaicosa-family mixed-length case-variant-with-digit raw literal)u21"_tag;
static constexpr auto DecoyFamilyPhiCaseUpperDigitMedium = R"PHI21(\x74\x61\x67 marker in escaped plain
multiline hexaicosaicosaicosaicosa-family mixed-length case-variant-with-digit raw literal)PHI21"_tag;
static constexpr auto DecoyFamilyPhiCaseMixedDigitLong = R"Ph21LongestMix(\u0074\u0061\u0067 marker in escaped plain
multiline hexaicosaicosaicosaicosa-family mixed-length case-variant-with-digit raw literal)Ph21LongestMix"_tag;

static constexpr auto DecoyFamilyChiCaseLowerDigitShort = R"v22(\x74\x61\x67 marker in escaped plain
multiline hexaicosaicosaicosaicosa-family mixed-length case-variant-with-digit raw literal)v22"_tag;
static constexpr auto DecoyFamilyChiCaseUpperDigitMedium = R"CHI22(\x74\x61\x67 marker in escaped plain
multiline hexaicosaicosaicosaicosa-family mixed-length case-variant-with-digit raw literal)CHI22"_tag;
static constexpr auto DecoyFamilyChiCaseMixedDigitLong = R"Ch22LongestMix(\u0074\u0061\u0067 marker in escaped plain
multiline hexaicosaicosaicosaicosa-family mixed-length case-variant-with-digit raw literal)Ch22LongestMix"_tag;

static constexpr auto DecoyFamilyPsiCaseLowerDigitShort = R"w23(\x74\x61\x67 marker in escaped plain
multiline hexaicosaicosaicosaicosa-family mixed-length case-variant-with-digit raw literal)w23"_tag;
static constexpr auto DecoyFamilyPsiCaseUpperDigitMedium = R"PSI23(\x74\x61\x67 marker in escaped plain
multiline hexaicosaicosaicosaicosa-family mixed-length case-variant-with-digit raw literal)PSI23"_tag;
static constexpr auto DecoyFamilyPsiCaseMixedDigitLong = R"Ps23LongestMix(\u0074\u0061\u0067 marker in escaped plain
multiline hexaicosaicosaicosaicosa-family mixed-length case-variant-with-digit raw literal)Ps23LongestMix"_tag;

static constexpr auto DecoyFamilyOmegaCaseLowerDigitShort = R"x24(\x74\x61\x67 marker in escaped plain
multiline hexaicosaicosaicosaicosa-family mixed-length case-variant-with-digit raw literal)x24"_tag;
static constexpr auto DecoyFamilyOmegaCaseUpperDigitMedium = R"OMEGA24(\x74\x61\x67 marker in escaped plain
multiline hexaicosaicosaicosaicosa-family mixed-length case-variant-with-digit raw literal)OMEGA24"_tag;
static constexpr auto DecoyFamilyOmegaCaseMixedDigitLong = R"Om24LongestMix(\u0074\u0061\u0067 marker in escaped plain
multiline hexaicosaicosaicosaicosa-family mixed-length case-variant-with-digit raw literal)Om24LongestMix"_tag;

static constexpr auto DecoyFamilyAlphaPrimeCaseLowerDigitShort = R"y25(\x74\x61\x67 marker in escaped plain
multiline hexaicosaicosaicosaicosa-family mixed-length case-variant-with-digit raw literal)y25"_tag;
static constexpr auto DecoyFamilyAlphaPrimeCaseUpperDigitMedium = R"ALPHAPRIME25(\x74\x61\x67 marker in escaped plain
multiline hexaicosaicosaicosaicosa-family mixed-length case-variant-with-digit raw literal)ALPHAPRIME25"_tag;
static constexpr auto DecoyFamilyAlphaPrimeCaseMixedDigitLong = R"Ap25LongestMix(\u0074\u0061\u0067 marker in escaped plain
multiline hexaicosaicosaicosaicosa-family mixed-length case-variant-with-digit raw literal)Ap25LongestMix"_tag;

static constexpr auto DecoyFamilyBetaPrimeCaseLowerDigitShort = R"z26(\x74\x61\x67 marker in escaped plain
multiline hexaicosaicosaicosaicosa-family mixed-length case-variant-with-digit raw literal)z26"_tag;
static constexpr auto DecoyFamilyBetaPrimeCaseUpperDigitMedium = R"BETAPRIME26(\x74\x61\x67 marker in escaped plain
multiline hexaicosaicosaicosaicosa-family mixed-length case-variant-with-digit raw literal)BETAPRIME26"_tag;
static constexpr auto DecoyFamilyBetaPrimeCaseMixedDigitLong = R"Bp26LongestMix(\u0074\u0061\u0067 marker in escaped plain
multiline hexaicosaicosaicosaicosa-family mixed-length case-variant-with-digit raw literal)Bp26LongestMix"_tag;

static constexpr auto DecoyFamilyGammaPrimeCaseLowerDigitShort = R"aa27(\x74\x61\x67 marker in escaped plain
multiline hexaicosaicosaicosaicosa-family mixed-length case-variant-with-digit raw literal)aa27"_tag;
static constexpr auto DecoyFamilyGammaPrimeCaseUpperDigitMedium = R"GAMMAPRIME27(\x74\x61\x67 marker in escaped plain
multiline hexaicosaicosaicosaicosa-family mixed-length case-variant-with-digit raw literal)GAMMAPRIME27"_tag;
static constexpr auto DecoyFamilyGammaPrimeCaseMixedDigitLong = R"Gp27LongestMix(\u0074\u0061\u0067 marker in escaped plain
multiline hexaicosaicosaicosaicosa-family mixed-length case-variant-with-digit raw literal)Gp27LongestMix"_tag;

static constexpr auto DecoyFamilyDeltaPrimeCaseLowerDigitShort = R"ab28(\x74\x61\x67 marker in escaped plain
multiline hexaicosaicosaicosaicosa-family mixed-length case-variant-with-digit raw literal)ab28"_tag;
static constexpr auto DecoyFamilyDeltaPrimeCaseUpperDigitMedium = R"DELTAPRIME28(\x74\x61\x67 marker in escaped plain
multiline hexaicosaicosaicosaicosa-family mixed-length case-variant-with-digit raw literal)DELTAPRIME28"_tag;
static constexpr auto DecoyFamilyDeltaPrimeCaseMixedDigitLong = R"Dp28LongestMix(\u0074\u0061\u0067 marker in escaped plain
multiline hexaicosaicosaicosaicosa-family mixed-length case-variant-with-digit raw literal)Dp28LongestMix"_tag;

static constexpr auto DecoyFamilyEpsilonPrimeCaseLowerDigitShort = R"ac29(\x74\x61\x67 marker in escaped plain
multiline hexaicosaicosaicosaicosa-family mixed-length case-variant-with-digit raw literal)ac29"_tag;
static constexpr auto DecoyFamilyEpsilonPrimeCaseUpperDigitMedium = R"EPSILONPRIME29(\x74\x61\x67 marker in escaped plain
multiline hexaicosaicosaicosaicosa-family mixed-length case-variant-with-digit raw literal)EPSILONPRIME29"_tag;
static constexpr auto DecoyFamilyEpsilonPrimeCaseMixedDigitLong = R"Ep29LongestMix(\u0074\u0061\u0067 marker in escaped plain
multiline hexaicosaicosaicosaicosa-family mixed-length case-variant-with-digit raw literal)Ep29LongestMix"_tag;

static constexpr auto DecoyFamilyZetaPrimeCaseLowerDigitShort = R"ad30(\x74\x61\x67 marker in escaped plain
multiline hexaicosaicosaicosaicosa-family mixed-length case-variant-with-digit raw literal)ad30"_tag;
static constexpr auto DecoyFamilyZetaPrimeCaseUpperDigitMedium = R"ZETAPRIME30(\x74\x61\x67 marker in escaped plain
multiline hexaicosaicosaicosaicosa-family mixed-length case-variant-with-digit raw literal)ZETAPRIME30"_tag;
static constexpr auto DecoyFamilyZetaPrimeCaseMixedDigitLong = R"Zp30LongestMix(\u0074\u0061\u0067 marker in escaped plain
multiline hexaicosaicosaicosaicosa-family mixed-length case-variant-with-digit raw literal)Zp30LongestMix"_tag;

static constexpr auto DecoyFamilyEtaPrimeCaseLowerDigitShort = R"ae31(\x74\x61\x67 marker in escaped plain
multiline hexaicosaicosaicosaicosa-family mixed-length case-variant-with-digit raw literal)ae31"_tag;
static constexpr auto DecoyFamilyEtaPrimeCaseUpperDigitMedium = R"ETAPRIME31(\x74\x61\x67 marker in escaped plain
multiline hexaicosaicosaicosaicosa-family mixed-length case-variant-with-digit raw literal)ETAPRIME31"_tag;
static constexpr auto DecoyFamilyEtaPrimeCaseMixedDigitLong = R"Et31LongestMix(\u0074\u0061\u0067 marker in escaped plain
multiline hexaicosaicosaicosaicosa-family mixed-length case-variant-with-digit raw literal)Et31LongestMix"_tag;

static constexpr auto DecoyFamilyThetaPrimeCaseLowerDigitShort = R"af32(\x74\x61\x67 marker in escaped plain
multiline hexaicosaicosaicosaicosa-family mixed-length case-variant-with-digit raw literal)af32"_tag;
static constexpr auto DecoyFamilyThetaPrimeCaseUpperDigitMedium = R"THETAPRIME32(\x74\x61\x67 marker in escaped plain
multiline hexaicosaicosaicosaicosa-family mixed-length case-variant-with-digit raw literal)THETAPRIME32"_tag;
static constexpr auto DecoyFamilyThetaPrimeCaseMixedDigitLong = R"Th32LongestMix(\u0074\u0061\u0067 marker in escaped plain
multiline hexaicosaicosaicosaicosa-family mixed-length case-variant-with-digit raw literal)Th32LongestMix"_tag;

static constexpr auto DecoyFamilyIotaPrimeCaseLowerDigitShort = R"ag33(\x74\x61\x67 marker in escaped plain
multiline hexaicosaicosaicosaicosa-family mixed-length case-variant-with-digit raw literal)ag33"_tag;
static constexpr auto DecoyFamilyIotaPrimeCaseUpperDigitMedium = R"IOTAPRIME33(\x74\x61\x67 marker in escaped plain
multiline hexaicosaicosaicosaicosa-family mixed-length case-variant-with-digit raw literal)IOTAPRIME33"_tag;
static constexpr auto DecoyFamilyIotaPrimeCaseMixedDigitLong = R"Ip33LongestMix(\u0074\u0061\u0067 marker in escaped plain
multiline hexaicosaicosaicosaicosa-family mixed-length case-variant-with-digit raw literal)Ip33LongestMix"_tag;

static constexpr auto DecoyFamilyKappaPrimeCaseLowerDigitShort = R"ah34(\x74\x61\x67 marker in escaped plain
multiline hexaicosaicosaicosaicosa-family mixed-length case-variant-with-digit raw literal)ah34"_tag;
static constexpr auto DecoyFamilyKappaPrimeCaseUpperDigitMedium = R"KAPPAPRIME34(\x74\x61\x67 marker in escaped plain
multiline hexaicosaicosaicosaicosa-family mixed-length case-variant-with-digit raw literal)KAPPAPRIME34"_tag;
static constexpr auto DecoyFamilyKappaPrimeCaseMixedDigitLong = R"Kp34LongestMix(\u0074\u0061\u0067 marker in escaped plain
multiline hexaicosaicosaicosaicosa-family mixed-length case-variant-with-digit raw literal)Kp34LongestMix"_tag;

static constexpr auto DecoyFamilyLambdaPrimeCaseLowerDigitShort = R"ai35(\x74\x61\x67 marker in escaped plain
multiline hexaicosaicosaicosaicosa-family mixed-length case-variant-with-digit raw literal)ai35"_tag;
static constexpr auto DecoyFamilyLambdaPrimeCaseUpperDigitMedium = R"LAMBDAPRIME35(\x74\x61\x67 marker in escaped plain
multiline hexaicosaicosaicosaicosa-family mixed-length case-variant-with-digit raw literal)LAMBDAPRIME35"_tag;
static constexpr auto DecoyFamilyLambdaPrimeCaseMixedDigitLong = R"Lp35LongestMix(\u0074\u0061\u0067 marker in escaped plain
multiline hexaicosaicosaicosaicosa-family mixed-length case-variant-with-digit raw literal)Lp35LongestMix"_tag;

static constexpr auto DecoyFamilyMuPrimeCaseLowerDigitShort = R"aj36(\x74\x61\x67 marker in escaped plain
multiline hexaicosaicosaicosaicosa-family mixed-length case-variant-with-digit raw literal)aj36"_tag;
static constexpr auto DecoyFamilyMuPrimeCaseUpperDigitMedium = R"MUPRIME36(\x74\x61\x67 marker in escaped plain
multiline hexaicosaicosaicosaicosa-family mixed-length case-variant-with-digit raw literal)MUPRIME36"_tag;
static constexpr auto DecoyFamilyMuPrimeCaseMixedDigitLong = R"Mp36LongestMix(\u0074\u0061\u0067 marker in escaped plain
multiline hexaicosaicosaicosaicosa-family mixed-length case-variant-with-digit raw literal)Mp36LongestMix"_tag;

static constexpr auto DecoyFamilyNuPrimeCaseLowerDigitShort = R"ak37(\x74\x61\x67 marker in escaped plain
multiline hexaicosaicosaicosaicosa-family mixed-length case-variant-with-digit raw literal)ak37"_tag;
static constexpr auto DecoyFamilyNuPrimeCaseUpperDigitMedium = R"NUPRIME37(\x74\x61\x67 marker in escaped plain
multiline hexaicosaicosaicosaicosa-family mixed-length case-variant-with-digit raw literal)NUPRIME37"_tag;
static constexpr auto DecoyFamilyNuPrimeCaseMixedDigitLong = R"Np37LongestMix(\u0074\u0061\u0067 marker in escaped plain
multiline hexaicosaicosaicosaicosa-family mixed-length case-variant-with-digit raw literal)Np37LongestMix"_tag;

static constexpr auto DecoyFamilyXiPrimeCaseLowerDigitShort = R"al38(\x74\x61\x67 marker in escaped plain
multiline hexaicosaicosaicosaicosa-family mixed-length case-variant-with-digit raw literal)al38"_tag;
static constexpr auto DecoyFamilyXiPrimeCaseUpperDigitMedium = R"XIPRIME38(\x74\x61\x67 marker in escaped plain
multiline hexaicosaicosaicosaicosa-family mixed-length case-variant-with-digit raw literal)XIPRIME38"_tag;
static constexpr auto DecoyFamilyXiPrimeCaseMixedDigitLong = R"Xp38LongestMix(\u0074\u0061\u0067 marker in escaped plain
multiline hexaicosaicosaicosaicosa-family mixed-length case-variant-with-digit raw literal)Xp38LongestMix"_tag;

static constexpr auto DecoyFamilyOmicronPrimeCaseLowerDigitShort = R"am39(\x74\x61\x67 marker in escaped plain
multiline hexaicosaicosaicosaicosa-family mixed-length case-variant-with-digit raw literal)am39"_tag;
static constexpr auto DecoyFamilyOmicronPrimeCaseUpperDigitMedium = R"OMICRONPRIME39(\x74\x61\x67 marker in escaped plain
multiline hexaicosaicosaicosaicosa-family mixed-length case-variant-with-digit raw literal)OMICRONPRIME39"_tag;
static constexpr auto DecoyFamilyOmicronPrimeCaseMixedDigitLong = R"Op39LongestMix(\u0074\u0061\u0067 marker in escaped plain
multiline hexaicosaicosaicosaicosa-family mixed-length case-variant-with-digit raw literal)Op39LongestMix"_tag;

static constexpr auto DecoyFamilyPiPrimeCaseLowerDigitShort = R"an40(\x74\x61\x67 marker in escaped plain
multiline hexaicosaicosaicosaicosa-family mixed-length case-variant-with-digit raw literal)an40"_tag;
static constexpr auto DecoyFamilyPiPrimeCaseUpperDigitMedium = R"PIPRIME40(\x74\x61\x67 marker in escaped plain
multiline hexaicosaicosaicosaicosa-family mixed-length case-variant-with-digit raw literal)PIPRIME40"_tag;
static constexpr auto DecoyFamilyPiPrimeCaseMixedDigitLong = R"Pp40LongestMix(\u0074\u0061\u0067 marker in escaped plain
multiline hexaicosaicosaicosaicosa-family mixed-length case-variant-with-digit raw literal)Pp40LongestMix"_tag;

static constexpr auto DecoyFamilyRhoPrimeCaseLowerDigitShort = R"ao41(\x74\x61\x67 marker in escaped plain
multiline hexaicosaicosaicosaicosa-family mixed-length case-variant-with-digit raw literal)ao41"_tag;
static constexpr auto DecoyFamilyRhoPrimeCaseUpperDigitMedium = R"RHOPRIME41(\x74\x61\x67 marker in escaped plain
multiline hexaicosaicosaicosaicosa-family mixed-length case-variant-with-digit raw literal)RHOPRIME41"_tag;
static constexpr auto DecoyFamilyRhoPrimeCaseMixedDigitLong = R"Rp41LongestMix(\u0074\u0061\u0067 marker in escaped plain
multiline hexaicosaicosaicosaicosa-family mixed-length case-variant-with-digit raw literal)Rp41LongestMix"_tag;

static constexpr auto DecoyFamilySigmaPrimeCaseLowerDigitShort = R"ap42(\x74\x61\x67 marker in escaped plain
multiline hexaicosaicosaicosaicosa-family mixed-length case-variant-with-digit raw literal)ap42"_tag;
static constexpr auto DecoyFamilySigmaPrimeCaseUpperDigitMedium = R"SIGMAPRIME42(\x74\x61\x67 marker in escaped plain
multiline hexaicosaicosaicosaicosa-family mixed-length case-variant-with-digit raw literal)SIGMAPRIME42"_tag;
static constexpr auto DecoyFamilySigmaPrimeCaseMixedDigitLong = R"Sp42LongestMix(\u0074\u0061\u0067 marker in escaped plain
multiline hexaicosaicosaicosaicosa-family mixed-length case-variant-with-digit raw literal)Sp42LongestMix"_tag;

static constexpr auto DecoyFamilyTauPrimeCaseLowerDigitShort = R"aq43(\x74\x61\x67 marker in escaped plain
multiline hexaicosaicosaicosaicosa-family mixed-length case-variant-with-digit raw literal)aq43"_tag;
static constexpr auto DecoyFamilyTauPrimeCaseUpperDigitMedium = R"TAUPRIME43(\x74\x61\x67 marker in escaped plain
multiline hexaicosaicosaicosaicosa-family mixed-length case-variant-with-digit raw literal)TAUPRIME43"_tag;
static constexpr auto DecoyFamilyTauPrimeCaseMixedDigitLong = R"Tp43LongestMix(\u0074\u0061\u0067 marker in escaped plain
multiline hexaicosaicosaicosaicosa-family mixed-length case-variant-with-digit raw literal)Tp43LongestMix"_tag;

static constexpr auto DecoyFamilyUpsilonPrimeCaseLowerDigitShort = R"ar44(\x74\x61\x67 marker in escaped plain
multiline hexaicosaicosaicosaicosa-family mixed-length case-variant-with-digit raw literal)ar44"_tag;
static constexpr auto DecoyFamilyUpsilonPrimeCaseUpperDigitMedium = R"UPSILONPRIME44(\x74\x61\x67 marker in escaped plain
multiline hexaicosaicosaicosaicosa-family mixed-length case-variant-with-digit raw literal)UPSILONPRIME44"_tag;
static constexpr auto DecoyFamilyUpsilonPrimeCaseMixedDigitLong = R"Up44LongestMix(\u0074\u0061\u0067 marker in escaped plain
multiline hexaicosaicosaicosaicosa-family mixed-length case-variant-with-digit raw literal)Up44LongestMix"_tag;

static constexpr auto DecoyFamilyPhiPrimeCaseLowerDigitShort = R"as45(\x74\x61\x67 marker in escaped plain
multiline hexaicosaicosaicosaicosa-family mixed-length case-variant-with-digit raw literal)as45"_tag;
static constexpr auto DecoyFamilyPhiPrimeCaseUpperDigitMedium = R"PHIPRIME45(\x74\x61\x67 marker in escaped plain
multiline hexaicosaicosaicosaicosa-family mixed-length case-variant-with-digit raw literal)PHIPRIME45"_tag;
static constexpr auto DecoyFamilyPhiPrimeCaseMixedDigitLong = R"Phi45LongestMix(\u0074\u0061\u0067 marker in escaped plain
multiline hexaicosaicosaicosaicosa-family mixed-length case-variant-with-digit raw literal)Phi45LongestMix"_tag;

static constexpr auto DecoyFamilyChiPrimeCaseLowerDigitShort = R"at46(\x74\x61\x67 marker in escaped plain
multiline hexaicosaicosaicosaicosa-family mixed-length case-variant-with-digit raw literal)at46"_tag;
static constexpr auto DecoyFamilyChiPrimeCaseUpperDigitMedium = R"CHIPRIME46(\x74\x61\x67 marker in escaped plain
multiline hexaicosaicosaicosaicosa-family mixed-length case-variant-with-digit raw literal)CHIPRIME46"_tag;
static constexpr auto DecoyFamilyChiPrimeCaseMixedDigitLong = R"Chi46LongestMix(\u0074\u0061\u0067 marker in escaped plain
multiline hexaicosaicosaicosaicosa-family mixed-length case-variant-with-digit raw literal)Chi46LongestMix"_tag;

static constexpr auto DecoyFamilyPsiPrimeCaseLowerDigitShort = R"au47(\x74\x61\x67 marker in escaped plain
multiline hexaicosaicosaicosaicosa-family mixed-length case-variant-with-digit raw literal)au47"_tag;
static constexpr auto DecoyFamilyPsiPrimeCaseUpperDigitMedium = R"PSIPRIME47(\x74\x61\x67 marker in escaped plain
multiline hexaicosaicosaicosaicosa-family mixed-length case-variant-with-digit raw literal)PSIPRIME47"_tag;
static constexpr auto DecoyFamilyPsiPrimeCaseMixedDigitLong = R"Psi47LongestMix(\u0074\u0061\u0067 marker in escaped plain
multiline hexaicosaicosaicosaicosa-family mixed-length case-variant-with-digit raw literal)Psi47LongestMix"_tag;

static constexpr auto DecoyFamilyOmegaPrimeCaseLowerDigitShort = R"av48(\x74\x61\x67 marker in escaped plain
multiline hexaicosaicosaicosaicosa-family mixed-length case-variant-with-digit raw literal)av48"_tag;
static constexpr auto DecoyFamilyOmegaPrimeCaseUpperDigitMedium = R"OMEGAPRIME48(\x74\x61\x67 marker in escaped plain
multiline hexaicosaicosaicosaicosa-family mixed-length case-variant-with-digit raw literal)OMEGAPRIME48"_tag;
static constexpr auto DecoyFamilyOmegaPrimeCaseMixedDigitLong = R"Om48LongestMix(\u0074\u0061\u0067 marker in escaped plain
multiline hexaicosaicosaicosaicosa-family mixed-length case-variant-with-digit raw literal)Om48LongestMix"_tag;

static constexpr auto DecoyFamilyAlphaDoublePrimeCaseLowerDigitShort = R"aw49(\x74\x61\x67 marker in escaped plain
multiline hexaicosaicosaicosaicosa-family mixed-length case-variant-with-digit raw literal)aw49"_tag;
static constexpr auto DecoyFamilyAlphaDoublePrimeCaseUpperDigitMedium = R"ALPHADP49(\x74\x61\x67 marker in escaped plain
multiline hexaicosaicosaicosaicosa-family mixed-length case-variant-with-digit raw literal)ALPHADP49"_tag;
static constexpr auto DecoyFamilyAlphaDoublePrimeCaseMixedDigitLong = R"Adp49LongestMix(\u0074\u0061\u0067 marker in escaped plain
multiline hexaicosaicosaicosaicosa-family mixed-length case-variant-with-digit raw literal)Adp49LongestMix"_tag;

static constexpr auto DecoyFamilyBetaDoublePrimeCaseLowerDigitShort = R"ax50(\x74\x61\x67 marker in escaped plain
multiline hexaicosaicosaicosaicosa-family mixed-length case-variant-with-digit raw literal)ax50"_tag;
static constexpr auto DecoyFamilyBetaDoublePrimeCaseUpperDigitMedium = R"BETADP50(\x74\x61\x67 marker in escaped plain
multiline hexaicosaicosaicosaicosa-family mixed-length case-variant-with-digit raw literal)BETADP50"_tag;
static constexpr auto DecoyFamilyBetaDoublePrimeCaseMixedDigitLong = R"Bdp50LongestMix(\u0074\u0061\u0067 marker in escaped plain
multiline hexaicosaicosaicosaicosa-family mixed-length case-variant-with-digit raw literal)Bdp50LongestMix"_tag;

static constexpr auto DecoyFamilyGammaDoublePrimeCaseLowerDigitShort = R"ay51(\x74\x61\x67 marker in escaped plain
multiline hexaicosaicosaicosaicosa-family mixed-length case-variant-with-digit raw literal)ay51"_tag;
static constexpr auto DecoyFamilyGammaDoublePrimeCaseUpperDigitMedium = R"GAMMADP51(\x74\x61\x67 marker in escaped plain
multiline hexaicosaicosaicosaicosa-family mixed-length case-variant-with-digit raw literal)GAMMADP51"_tag;
static constexpr auto DecoyFamilyGammaDoublePrimeCaseMixedDigitLong = R"Gdp51LongestMix(\u0074\u0061\u0067 marker in escaped plain
multiline hexaicosaicosaicosaicosa-family mixed-length case-variant-with-digit raw literal)Gdp51LongestMix"_tag;

static constexpr auto DecoyFamilyDeltaDoublePrimeCaseLowerDigitShort = R"az52(\x74\x61\x67 marker in escaped plain
multiline hexaicosaicosaicosaicosa-family mixed-length case-variant-with-digit raw literal)az52"_tag;
static constexpr auto DecoyFamilyDeltaDoublePrimeCaseUpperDigitMedium = R"DELTADP52(\x74\x61\x67 marker in escaped plain
multiline hexaicosaicosaicosaicosa-family mixed-length case-variant-with-digit raw literal)DELTADP52"_tag;
static constexpr auto DecoyFamilyDeltaDoublePrimeCaseMixedDigitLong = R"Ddp52LongestMix(\u0074\u0061\u0067 marker in escaped plain
multiline hexaicosaicosaicosaicosa-family mixed-length case-variant-with-digit raw literal)Ddp52LongestMix"_tag;

static constexpr auto DecoyFamilyEpsilonDoublePrimeCaseLowerDigitShort = R"ba53(\x74\x61\x67 marker in escaped plain
multiline hexaicosaicosaicosaicosa-family mixed-length case-variant-with-digit raw literal)ba53"_tag;
static constexpr auto DecoyFamilyEpsilonDoublePrimeCaseUpperDigitMedium = R"EPSILONDP53(\x74\x61\x67 marker in escaped plain
multiline hexaicosaicosaicosaicosa-family mixed-length case-variant-with-digit raw literal)EPSILONDP53"_tag;
static constexpr auto DecoyFamilyEpsilonDoublePrimeCaseMixedDigitLong = R"Edp53LongestMix(\u0074\u0061\u0067 marker in escaped plain
multiline hexaicosaicosaicosaicosa-family mixed-length case-variant-with-digit raw literal)Edp53LongestMix"_tag;

static constexpr auto DecoyFamilyZetaDoublePrimeCaseLowerDigitShort = R"bb54(\x74\x61\x67 marker in escaped plain
multiline hexaicosaicosaicosaicosa-family mixed-length case-variant-with-digit raw literal)bb54"_tag;
static constexpr auto DecoyFamilyZetaDoublePrimeCaseUpperDigitMedium = R"ZETADP54(\x74\x61\x67 marker in escaped plain
multiline hexaicosaicosaicosaicosa-family mixed-length case-variant-with-digit raw literal)ZETADP54"_tag;
static constexpr auto DecoyFamilyZetaDoublePrimeCaseMixedDigitLong = R"Zdp54LongestMix(\u0074\u0061\u0067 marker in escaped plain
multiline hexaicosaicosaicosaicosa-family mixed-length case-variant-with-digit raw literal)Zdp54LongestMix"_tag;

static constexpr auto DecoyFamilyEtaDoublePrimeCaseLowerDigitShort = R"bc55(\x74\x61\x67 marker in escaped plain
multiline hexaicosaicosaicosaicosa-family mixed-length case-variant-with-digit raw literal)bc55"_tag;
static constexpr auto DecoyFamilyEtaDoublePrimeCaseUpperDigitMedium = R"ETADP55(\x74\x61\x67 marker in escaped plain
multiline hexaicosaicosaicosaicosa-family mixed-length case-variant-with-digit raw literal)ETADP55"_tag;
static constexpr auto DecoyFamilyEtaDoublePrimeCaseMixedDigitLong = R"Edp55LongestMix(\u0074\u0061\u0067 marker in escaped plain
multiline hexaicosaicosaicosaicosa-family mixed-length case-variant-with-digit raw literal)Edp55LongestMix"_tag;

static constexpr auto DecoyFamilyThetaDoublePrimeCaseLowerDigitShort = R"bd56(\x74\x61\x67 marker in escaped plain
multiline hexaicosaicosaicosaicosa-family mixed-length case-variant-with-digit raw literal)bd56"_tag;
static constexpr auto DecoyFamilyThetaDoublePrimeCaseUpperDigitMedium = R"THETADP56(\x74\x61\x67 marker in escaped plain
multiline hexaicosaicosaicosaicosa-family mixed-length case-variant-with-digit raw literal)THETADP56"_tag;
static constexpr auto DecoyFamilyThetaDoublePrimeCaseMixedDigitLong = R"Tdp56LongestMix(\u0074\u0061\u0067 marker in escaped plain
multiline hexaicosaicosaicosaicosa-family mixed-length case-variant-with-digit raw literal)Tdp56LongestMix"_tag;

static constexpr auto DecoyFamilyIotaDoublePrimeCaseLowerDigitShort = R"be57(\x74\x61\x67 marker in escaped plain
multiline hexaicosaicosaicosaicosa-family mixed-length case-variant-with-digit raw literal)be57"_tag;
static constexpr auto DecoyFamilyIotaDoublePrimeCaseUpperDigitMedium = R"IOTADP57(\x74\x61\x67 marker in escaped plain
multiline hexaicosaicosaicosaicosa-family mixed-length case-variant-with-digit raw literal)IOTADP57"_tag;
static constexpr auto DecoyFamilyIotaDoublePrimeCaseMixedDigitLong = R"Idp57LongestMix(\u0074\u0061\u0067 marker in escaped plain
multiline hexaicosaicosaicosaicosa-family mixed-length case-variant-with-digit raw literal)Idp57LongestMix"_tag;

static constexpr auto DecoyFamilyKappaDoublePrimeCaseLowerDigitShort = R"bf58(\x74\x61\x67 marker in escaped plain
multiline hexaicosaicosaicosaicosa-family mixed-length case-variant-with-digit raw literal)bf58"_tag;
static constexpr auto DecoyFamilyKappaDoublePrimeCaseUpperDigitMedium = R"KAPPADP58(\x74\x61\x67 marker in escaped plain
multiline hexaicosaicosaicosaicosa-family mixed-length case-variant-with-digit raw literal)KAPPADP58"_tag;
static constexpr auto DecoyFamilyKappaDoublePrimeCaseMixedDigitLong = R"Kdp58LongestMix(\u0074\u0061\u0067 marker in escaped plain
multiline hexaicosaicosaicosaicosa-family mixed-length case-variant-with-digit raw literal)Kdp58LongestMix"_tag;

static constexpr auto DecoyFamilyLambdaDoublePrimeCaseLowerDigitShort = R"bg59(\x74\x61\x67 marker in escaped plain
multiline hexaicosaicosaicosaicosa-family mixed-length case-variant-with-digit raw literal)bg59"_tag;
static constexpr auto DecoyFamilyLambdaDoublePrimeCaseUpperDigitMedium = R"LAMBDADP59(\x74\x61\x67 marker in escaped plain
multiline hexaicosaicosaicosaicosa-family mixed-length case-variant-with-digit raw literal)LAMBDADP59"_tag;
static constexpr auto DecoyFamilyLambdaDoublePrimeCaseMixedDigitLong = R"Ldp59LongestMix(\u0074\u0061\u0067 marker in escaped plain
multiline hexaicosaicosaicosaicosa-family mixed-length case-variant-with-digit raw literal)Ldp59LongestMix"_tag;

static constexpr auto DecoyFamilyMuDoublePrimeCaseLowerDigitShort = R"bh60(\x74\x61\x67 marker in escaped plain
multiline hexaicosaicosaicosaicosa-family mixed-length case-variant-with-digit raw literal)bh60"_tag;
static constexpr auto DecoyFamilyMuDoublePrimeCaseUpperDigitMedium = R"MUDP60(\x74\x61\x67 marker in escaped plain
multiline hexaicosaicosaicosaicosa-family mixed-length case-variant-with-digit raw literal)MUDP60"_tag;
static constexpr auto DecoyFamilyMuDoublePrimeCaseMixedDigitLong = R"Mdp60LongestMix(\u0074\u0061\u0067 marker in escaped plain
multiline hexaicosaicosaicosaicosa-family mixed-length case-variant-with-digit raw literal)Mdp60LongestMix"_tag;

static constexpr auto DecoyFamilyNuDoublePrimeCaseLowerDigitShort = R"bi61(\x74\x61\x67 marker in escaped plain
multiline hexaicosaicosaicosaicosa-family mixed-length case-variant-with-digit raw literal)bi61"_tag;
static constexpr auto DecoyFamilyNuDoublePrimeCaseUpperDigitMedium = R"NUDP61(\x74\x61\x67 marker in escaped plain
multiline hexaicosaicosaicosaicosa-family mixed-length case-variant-with-digit raw literal)NUDP61"_tag;
static constexpr auto DecoyFamilyNuDoublePrimeCaseMixedDigitLong = R"Ndp61LongestMix(\u0074\u0061\u0067 marker in escaped plain
multiline hexaicosaicosaicosaicosa-family mixed-length case-variant-with-digit raw literal)Ndp61LongestMix"_tag;

static constexpr auto DecoyFamilyXiDoublePrimeCaseLowerDigitShort = R"bj62(\x74\x61\x67 marker in escaped plain
multiline hexaicosaicosaicosaicosa-family mixed-length case-variant-with-digit raw literal)bj62"_tag;
static constexpr auto DecoyFamilyXiDoublePrimeCaseUpperDigitMedium = R"XIDP62(\x74\x61\x67 marker in escaped plain
multiline hexaicosaicosaicosaicosa-family mixed-length case-variant-with-digit raw literal)XIDP62"_tag;
static constexpr auto DecoyFamilyXiDoublePrimeCaseMixedDigitLong = R"Xdp62LongestMix(\u0074\u0061\u0067 marker in escaped plain
multiline hexaicosaicosaicosaicosa-family mixed-length case-variant-with-digit raw literal)Xdp62LongestMix"_tag;

static constexpr auto DecoyFamilyOmicronDoublePrimeCaseLowerDigitShort = R"bk63(\x74\x61\x67 marker in escaped plain
multiline hexaicosaicosaicosaicosa-family mixed-length case-variant-with-digit raw literal)bk63"_tag;
static constexpr auto DecoyFamilyOmicronDoublePrimeCaseUpperDigitMedium = R"OMICRONDP63(\x74\x61\x67 marker in escaped plain
multiline hexaicosaicosaicosaicosa-family mixed-length case-variant-with-digit raw literal)OMICRONDP63"_tag;
static constexpr auto DecoyFamilyOmicronDoublePrimeCaseMixedDigitLong = R"Odp63LongestMix(\u0074\u0061\u0067 marker in escaped plain
multiline hexaicosaicosaicosaicosa-family mixed-length case-variant-with-digit raw literal)Odp63LongestMix"_tag;

static constexpr auto DecoyFamilyPiDoublePrimeCaseLowerDigitShort = R"bl64(\x74\x61\x67 marker in escaped plain
multiline hexaicosaicosaicosaicosa-family mixed-length case-variant-with-digit raw literal)bl64"_tag;
static constexpr auto DecoyFamilyPiDoublePrimeCaseUpperDigitMedium = R"PIDP64(\x74\x61\x67 marker in escaped plain
multiline hexaicosaicosaicosaicosa-family mixed-length case-variant-with-digit raw literal)PIDP64"_tag;
static constexpr auto DecoyFamilyPiDoublePrimeCaseMixedDigitLong = R"Pdp64LongestMix(\u0074\u0061\u0067 marker in escaped plain
multiline hexaicosaicosaicosaicosa-family mixed-length case-variant-with-digit raw literal)Pdp64LongestMix"_tag;

static constexpr auto DecoyFamilyRhoDoublePrimeCaseLowerDigitShort = R"bm65(\x74\x61\x67 marker in escaped plain
multiline hexaicosaicosaicosaicosa-family mixed-length case-variant-with-digit raw literal)bm65"_tag;
static constexpr auto DecoyFamilyRhoDoublePrimeCaseUpperDigitMedium = R"RHODP65(\x74\x61\x67 marker in escaped plain
multiline hexaicosaicosaicosaicosa-family mixed-length case-variant-with-digit raw literal)RHODP65"_tag;
static constexpr auto DecoyFamilyRhoDoublePrimeCaseMixedDigitLong = R"Rdp65LongestMix(\u0074\u0061\u0067 marker in escaped plain
multiline hexaicosaicosaicosaicosa-family mixed-length case-variant-with-digit raw literal)Rdp65LongestMix"_tag;

static constexpr auto DecoyFamilySigmaDoublePrimeCaseLowerDigitShort = R"bn66(\x74\x61\x67 marker in escaped plain
multiline hexaicosaicosaicosaicosa-family mixed-length case-variant-with-digit raw literal)bn66"_tag;
static constexpr auto DecoyFamilySigmaDoublePrimeCaseUpperDigitMedium = R"SIGMADP66(\x74\x61\x67 marker in escaped plain
multiline hexaicosaicosaicosaicosa-family mixed-length case-variant-with-digit raw literal)SIGMADP66"_tag;
static constexpr auto DecoyFamilySigmaDoublePrimeCaseMixedDigitLong = R"Sdp66LongestMix(\u0074\u0061\u0067 marker in escaped plain
multiline hexaicosaicosaicosaicosa-family mixed-length case-variant-with-digit raw literal)Sdp66LongestMix"_tag;
using GoodAlias = int;
