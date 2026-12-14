#include "class.hpp"


void BLUBCOMPILER::Set(const char* Ptr) {
    mProgram = Ptr;
}

COMPILERRESULT BLUBCOMPILER::Compile() {
    return COMPILERRESULT::OK;
}