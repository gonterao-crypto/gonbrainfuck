#pragma once

#include "../core.hpp"
#include <iostream>
#include <ios>
#include <string>
#include <string_view>
#include <filesystem>
namespace fs = std::filesystem;

enum class PARSENAMETYPE {
    None,
    Path,
    Code
};

enum class INLANGUAGETYPE {
    BrainFuck = 1,
    JPBrainCrash = 2,
    Ook = 3,
    Blub = 4
};

enum class OUTLANGUAGETYPE {
    BrainFuck = 1,
    JPBrainCrash = 2,
    Ook = 3,
    Blub = 4
};

enum class ALLLANGUAGETYPE {
    BrainFuck = 1,
    JPBrainCrash = 2,
    Ook = 3,
    Blub = 4
};

enum class INFCMODE {
    File,
    InlineCode
};

enum class OUTFCMODE {
    File,
    Console
};

enum class RUNMODE {
    Convert,
    Run,
    ConvertRun
};

enum class CONVERTSTEPTYPE {
    Compile,
    Decompile
};

struct CONVERTSTEP {
    CONVERTSTEPTYPE Type = CONVERTSTEPTYPE::Compile;
    ALLLANGUAGETYPE NowLanguage = ALLLANGUAGETYPE::BrainFuck;
    ALLLANGUAGETYPE ToLanguage = ALLLANGUAGETYPE::BrainFuck;

    std::string Str{};
};

struct RUNINFO {
    INLANGUAGETYPE InType = INLANGUAGETYPE::BrainFuck;
    OUTLANGUAGETYPE OutType = OUTLANGUAGETYPE::BrainFuck;
    INFCMODE InMode = INFCMODE::InlineCode;
    OUTFCMODE OutMode = OUTFCMODE::Console;
    std::string InCode{};
    std::string InFilepath{};
    std::string OutFilepath{};
    std::ostream* LogFilePath = nullptr;
    bool IsRun = true;
    RUNMODE RunMode = RUNMODE::ConvertRun;
    std::vector<CONVERTSTEP> PipeLine{};
};