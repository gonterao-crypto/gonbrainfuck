#pragma once

#include "../core.hpp"
#include "../planguage.hpp"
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

enum class INFCMODE {
    File,
    InlineCode
};

enum class OUTFCMODE {
    File,
    Console
};

enum class RUNMODE : uint8_t {
    Convert = 0b01,
    Run = 0b10
};

enum class CONVERTSTEPTYPE {
    Compile,
    Decompile
};




inline constexpr RUNMODE operator|(RUNMODE a, RUNMODE b) {
    return s_c<RUNMODE>(s_c<uint8_t>(a) | s_c<uint8_t>(b));
}
inline constexpr RUNMODE operator&(RUNMODE a, RUNMODE b) {
    return s_c<RUNMODE>(s_c<uint8_t>(a) & s_c<uint8_t>(b));
}
inline constexpr RUNMODE operator|=(RUNMODE& a, RUNMODE b) {
    a = a | b;
    return a;
}
inline constexpr bool r2b(RUNMODE a) {
    return s_c<bool>(a);
}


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
    RUNMODE RunMode = RUNMODE::Convert | RUNMODE::Run;
    std::vector<CONVERTSTEP> PipeLine{};
};