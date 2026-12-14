#pragma once

#include "../core.hpp"
#include <string>

class BLUBCOMPILER {
    public:
        void Set(const char* Ptr);
        COMPILERRESULT Compile();
    private:
        std::string mBlubCode{};
        std::string mOokCode{};
};