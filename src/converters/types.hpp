#pragma once
#include "../planguage.hpp"

class APPCONVERTER;

enum class CONVERTRESULT;

using F_CONVERTFUNC = CONVERTRESULT (APPCONVERTER::*)(const std::string& Str, std::string& Out);

struct CONVERTSTEP {
    F_CONVERTFUNC Func = nullptr;
};
