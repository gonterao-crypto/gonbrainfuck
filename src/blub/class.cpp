#include "class.hpp"


void BLUBCOMPILER::Set(const char* Ptr) {
    mBlubCode = Ptr;
}

void BLUBCOMPILER::SetOokCode(const char* Ptr) {
    mOokCode = Ptr;
}

const char* BLUBCOMPILER::GetOokCode() {
    return mOokCode.c_str();
}

const char* BLUBCOMPILER::GetBlubCode() {
    return mBlubCode.c_str();
}