#pragma once
#include "../planguage.hpp"

class APPCONVERTER;

enum class CONVERTRESULT {
    OK,
    InvalidTokenCount,
    InvalidToken,
    UndefinedToken
};

using F_CONVERTFUNC = CONVERTRESULT (APPCONVERTER::*)(const std::string& Str, std::string& Out);

constexpr inline const char* GetConvertResultStr(const CONVERTRESULT a) {
    switch (a) {
        case CONVERTRESULT::OK: { return "OK"; }
        case CONVERTRESULT::InvalidTokenCount: { return "InvalidTokenCount"; }
        case CONVERTRESULT::InvalidToken: { return "InvalidToken"; }
        case CONVERTRESULT::UndefinedToken: { return "UndefinedToken"; }
    }

    return "";
}

struct CONVERTSTEP {
    F_CONVERTFUNC Func = nullptr;
};