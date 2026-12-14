#include "class.hpp"

bool IsBlubCode(char b) {
    if (b == 'B') { return true; }
    if (b == 'u') { return true; }
    if (b == 'l') { return true; }
    if (b == 'b') { return true; }
    if (b == '!') { return true; }
    if (b == '?') { return true; }
    if (b == '.') { return true; }
    return false;
}

COMPILERRESULT BLUBCOMPILER::Compile() {
    mOokCode.clear();

    std::string buffer = "";
    for (int i = 0; i < mBlubCode.length(); ++i) {
        char n = mBlubCode[i];
        if (IsBlubCode(n)) {
            buffer += n;
        }
        if (buffer.length() >= 5) {
            if (buffer == "Blub!") {
                mOokCode += "Ook! ";
            } else if (buffer == "Blub?") {
                mOokCode += "Ook? ";
            } else if (buffer == "Blub.") {
                mOokCode += "Ook. ";
            }
            buffer = "";
        }
    }

    return COMPILERRESULT::OK;
}