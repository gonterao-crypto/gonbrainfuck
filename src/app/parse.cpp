#include "class.hpp"
#include <string>
#include <string_view>
#include <iostream>
#include INCLUDE_INDEX(../log)
#include "helper.hpp"


char GetStringChar(const std::string& a, int index) {
    if (a.length() <= index) {
        return '\0';
    }
    return a[index];
}

bool IsESChar(char c, bool isZero = true) {
    if (c == ' ') {
        return true;
    } else if (c == '=') {
        return true;
    } else if (c == '\0' && isZero) {
        return true;
    }
    return false;
}

bool IsESKChar(char c, bool isZero = true) {
    if (IsESChar(c)) {
        return true;
    } else if (c == ',') {
        return true;
    }
    return false;
}


void ESSkip(int& i, const std::string& b, bool (*ishandler)(char c, bool isZero) = IsESChar) {
    while ( ishandler( GetStringChar(b, i), false ) ) {
        ++i;
    }
}


std::string_view GetNextString(int& i, const std::string& b, bool (*ishandler)(char c, bool isZero) = IsESChar) {
    ESSkip(i, b, ishandler);
    int startPos = i;
    while ( !ishandler( GetStringChar(b, i), true ) ) {
        ++i;
    }
    std::string_view t = b;
    t = t.substr(startPos, i - startPos);
    return t;
}

PARSENAMETYPE GONBRAINFUCK::ArgsParseShortName(std::string_view s) {
    if (s == "h") {
        mRunInfo.IsRun = false;
    } else if (s == "i") {
        mRunInfo.InMode = INFCMODE::InlineCode;
        return PARSENAMETYPE::Code;
    } else if (s == "f") {
        mRunInfo.InMode = INFCMODE::File;
        return PARSENAMETYPE::Path;
    } else if (s == "o") {
        mRunInfo.OutMode = OUTFCMODE::File;
        return PARSENAMETYPE::Path;
    } else if (s == "c") {
        mRunInfo.RunMode = RUNMODE::Convert;
    } else if (s == "r") {
        mRunInfo.RunMode = RUNMODE::Run;
    } else if (s == "cr") {
        mRunInfo.RunMode = RUNMODE::ConvertRun;
    }
    return PARSENAMETYPE::None;
}

int GONBRAINFUCK::ArgsParse(int argc, char* argv[]) {
    std::string b = "";
    for (int i = 1; i < argc; ++i) {
        b += argv[i];
        b += ' ';
    }


    if (b.empty()) {
        mRunInfo.IsRun = false;
    } else {
        for (int i = 0; i < b.length(); ++i) {
            if (GetStringChar(b, i) == '-') {
                ++i;
                if (GetStringChar(b, i) == '-') {
                    ++i;
                    std::string_view s = GetNextString(i, b);

                    if (s == "help") {
                        mRunInfo.IsRun = false;
                    } else if (s == "inlinecode") {
                        std::string_view t = GetNextString(i, b);
                        mRunInfo.InMode = INFCMODE::InlineCode;
                        mRunInfo.InCode = t;
                    } else if (s == "input") {
                        std::string_view t = GetNextString(i, b);
                        mRunInfo.InMode = INFCMODE::File;
                        mRunInfo.InFilepath = t;

                        SetLanguagetype(t, mRunInfo.InType);
                    } else if (s == "output") {
                        std::string_view t = GetNextString(i, b);
                        mRunInfo.OutMode = OUTFCMODE::File;
                        mRunInfo.OutFilepath = t;

                        SetLanguagetype(t, mRunInfo.OutType);
                    } else if (s == "convert") {
                        mRunInfo.RunMode = RUNMODE::Convert;
                    } else if (s == "run") {
                        mRunInfo.RunMode = RUNMODE::Run;
                    } else if (s == "convertandrun") {
                        mRunInfo.RunMode = RUNMODE::ConvertRun;
                    }
                } else {

                    std::string_view s = b;
                    s = s.substr(i, 1);

                    bool IsFirst = true;
                    
                    while ( !IsESChar( GetStringChar(b, i) ) || IsFirst ) {
                        if (!IsFirst) { ++i; }
                        std::string_view s = b;
                        s = s.substr(i, 1);
                        PARSENAMETYPE a = ArgsParseShortName(s);

                        if (a == PARSENAMETYPE::Path || a == PARSENAMETYPE::Code) {
                            i += 2;
                            std::string_view t = GetNextString(i, b, IsESKChar);
                            if (s == "i") {
                                mRunInfo.InCode = t;
                            } else if (s == "f") {
                                mRunInfo.InFilepath = t;
                                SetLanguagetype(t, mRunInfo.InType);
                            } else if (s == "o") {
                                mRunInfo.OutFilepath = t;
                                SetLanguagetype(t, mRunInfo.OutType);
                            }
                        }
                        IsFirst = false;
                    }
                }
            }
        }
    }



    
    if (!mRunInfo.IsRun) {
        GConsoleOut("==========================Help==========================");
        GConsoleOut("+----+------------+---------------+---------------------+");
        GConsoleOut("|shrt|long name---|params---------|desc-----------------|");
        GConsoleOut("|-h  |--help      |none           |show help            |");
        GConsoleOut("|-i  |--inlinecode|[code]         |in code set          |");
        GConsoleOut("|-f  |--input     |[filepath]     |in file path set     |");
        GConsoleOut("|-o  |--output    |[filepath]     |out file path set    |");
        GConsoleOut("|-c  |--convert   |none           |set convert only mode|");
        GConsoleOut("|-r  |--run       |none           |set run only mode    |");
        GConsoleOut("|-cr |--convertrun|none           |-c + -r mode         |");
        GConsoleOut("+----+------------+---------------+---------------------+");
        return 0;
    }

    return 0;
}