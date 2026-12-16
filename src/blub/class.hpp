#pragma once

#include "../core.hpp"
#include <string>

class BLUBCOMPILER {
    public:
        void Set(const char* Ptr);
        void SetOokCode(const char* Ptr);
        COMPILERRESULT Compile();
        DECOMPILERRESULT DeCompile();
        const char* GetOokCode();
        const char* GetBlubCode();
    private:
        std::string mBlubCode{};
        std::string mOokCode{};
};