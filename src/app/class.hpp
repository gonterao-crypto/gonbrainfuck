#pragma once

#include "../core.hpp"
#include "../planguage.hpp"
#include INCLUDE_INDEX(../interpreter)
#include INCLUDE_INDEX(../ook)
#include INCLUDE_INDEX(../blub)
#include INCLUDE_INDEX(../log)
#include INCLUDE_INDEX(../converters)
#include <iostream>
#include <ios>
#include <string>
#include <string_view>
#include <filesystem>
namespace fs = std::filesystem;

#include "types.hpp"

class GONBRAINFUCK {
    public:
        int ArgsParse(int argc, char* argv[]);
        int Run();
    private:
        PARSENAMETYPE ArgsParseShortName(std::string_view s);
        void CreatePipeLine();
        RUNINFO mRunInfo{};
        APPCONVERTER mConverter{};
};