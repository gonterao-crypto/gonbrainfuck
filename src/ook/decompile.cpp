#include "class.hpp"

OOKDECOMPILERRESULT OOKCOMPILER::DeCompile() {
    mProgram = "";
    for (int i = 0; i < mBrainfuckCode.length(); ++i) {
        char& a = mBrainfuckCode[i];
        if (a == '>') {
            mProgram += "Ook. Ook? ";
        } else if (a == '<') {
            mProgram += "Ook? Ook. ";
        } else if (a == '+') {
            mProgram += "Ook. Ook. ";
        } else if (a == '-') {
            mProgram += "Ook! Ook! ";
        } else if (a == ',') {
            mProgram += "Ook. Ook! ";
        } else if (a == '.') {
            mProgram += "Ook! Ook. ";
        } else if (a == '[') {
            mProgram += "Ook! Ook? ";
        } else if (a == ']') {
            mProgram += "Ook? Ook! ";
        } else {
            if (mIsGonextMode) {
                if (a == '#') {
                    mProgram += "Ook? Ook? ";
                }
            }
        }
    }

    return OOKDECOMPILERRESULT::OK;
}
