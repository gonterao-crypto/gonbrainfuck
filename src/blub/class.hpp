#pragma once

#include "../core.hpp"
#include <string>

class BLUBCOMPILER {
    public:
        void Set(const char* Ptr);
        COMPILERRESULT Compile();
        const char* GetOokCode();
    private:
        std::string mBlubCode{};
        std::string mOokCode{};
};