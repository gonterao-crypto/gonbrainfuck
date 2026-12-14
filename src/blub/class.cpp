#include "class.hpp"


void BLUBCOMPILER::Set(const char* Ptr) {
    mBlubCode = Ptr;
}

const char* BLUBCOMPILER::GetOokCode() {
    return mOokCode.c_str();
}