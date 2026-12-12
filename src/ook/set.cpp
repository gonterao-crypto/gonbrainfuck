#include "class.hpp"

void OOKCOMPILER::Set(const char* ptr) {
    mProgram = ptr;
}
void OOKCOMPILER::SetBrainfuckCode(const char* ptr) {
    mBrainfuckCode = ptr;
}
const char* OOKCOMPILER::GetBrainfuckCode() {
    return mBrainfuckCode.c_str();
}
const char* OOKCOMPILER::GetOokCode() {
    return mProgram.c_str();
}
void OOKCOMPILER::SetGonExtMode(bool mode) {
    mIsGonextMode = mode;
}