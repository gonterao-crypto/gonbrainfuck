#pragma once

#include "../core.hpp"
#include INCLUDE_INDEX(../interpreter)
#include INCLUDE_INDEX(../ook)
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
    Ook = 3
};

enum class OUTLANGUAGETYPE {
    BrainFuck = 1,
    JPBrainCrash = 2,
    Ook = 3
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
};

class GONBRAINFUCK {
    public:
        int ArgsParse(int argc, char* argv[]);
        int Run();
    private:
        PARSENAMETYPE ArgsParseShortName(std::string_view s);
        RUNINFO mRunInfo{};
};