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

bool IsESChar(char c) {
    if (c == ' ') {
        return true;
    } else if (c == '=') {
        return true;
    } else if (c == '\0') {
        return true;
    }
    return false;
}

bool IsESKChar(char c) {
    if (IsESChar(c)) {
        return true;
    } else if (c == ',') {
        return true;
    }
    return false;
}


void ESSkip(int& i, const std::string& b, bool (*ishandler)(char c) = IsESChar) {
    while ( ishandler( GetStringChar(b, i) ) ) {
        ++i;
    }
}


std::string_view GetNextString(int& i, const std::string& b, bool (*ishandler)(char c) = IsESChar) {
    ESSkip(i, b, ishandler);
    int startPos = i;
    while ( !ishandler( GetStringChar(b, i) ) ) {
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
                    } else if (s == "imfile") {
                        std::string_view t = GetNextString(i, b);
                        mRunInfo.InMode = INFCMODE::File;
                        mRunInfo.InFilepath = t;
                    } else if (s == "output") {
                        std::string_view t = GetNextString(i, b);
                        mRunInfo.OutMode = OUTFCMODE::File;
                        mRunInfo.OutFilepath = t;
                        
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
                                fs::path path = mRunInfo.InFilepath;
                                ALLLANGUAGETYPE pathlanguage = GetLanguageTypeForExt(path);
                                if (pathlanguage == ALLLANGUAGETYPE::BrainFuck) {
                                    mRunInfo.InType = INLANGUAGETYPE::BrainFuck;
                                } else if (pathlanguage == ALLLANGUAGETYPE::Ook) {
                                    mRunInfo.InType = INLANGUAGETYPE::Ook;
                                }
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
        GConsoleOut("===Help==="); // TASK: ヘルプ画面の追加
        return 0;
    }

    return 0;
}