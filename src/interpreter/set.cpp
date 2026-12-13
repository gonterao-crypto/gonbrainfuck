#include "class.hpp"
#include <stack>

void BRAINFUCKINTERPRETER::Set(const char* text) {
    mProgram = text;
}

void BRAINFUCKINTERPRETER::SetOutStream(std::ostream* pStream) {
    mpOutStream = pStream;
}

void BRAINFUCKINTERPRETER::SetInStream(std::istream* pStream) {
    mpInStream = pStream;
}

void BRAINFUCKINTERPRETER::SetJPBrainCrashMode(bool flag) {
    mIsJPBrainCrash = flag;
}

void BRAINFUCKINTERPRETER::SetGonExtMode(bool flag) {
    mIsGonextMode = flag;
}

void BRAINFUCKINTERPRETER::SetIn255Mode(bool flag) {
    mIsIn255Mode = flag;
}


void BRAINFUCKINTERPRETER::Init() {
    mCells.resize(cDefaultTapeSize);
    mPc = 0;
}

void BRAINFUCKINTERPRETER::SetHandler(bool (*BRKFunc)(INTERPRETERBRKINFO info)) {
    mBRKFunc = BRKFunc;
}

uint8_t BRAINFUCKINTERPRETER::GetCell(size_t Address) {
    return mCells[Address].Data;
}

INTERPRETERCOMPILERESULT BRAINFUCKINTERPRETER::Compile() {
    const char* ptr = mProgram;
    while (*ptr != '\0') {
        if (*ptr == '>') {
            mInstructions.push_back({INTERPRETERINSTRUCTIONTYPE::PTRINC, 0});
        } else if (*ptr == '<') {
            mInstructions.push_back({INTERPRETERINSTRUCTIONTYPE::PTRDEC, 0});
        } else if (*ptr == '+') {
            mInstructions.push_back({INTERPRETERINSTRUCTIONTYPE::INC, 0});
        } else if (*ptr == '-') {
            mInstructions.push_back({INTERPRETERINSTRUCTIONTYPE::DEC, 0});
        } else if (*ptr == '.') {
            mInstructions.push_back({INTERPRETERINSTRUCTIONTYPE::OUT, 0});
        } else if (*ptr == ',') {
            mInstructions.push_back({INTERPRETERINSTRUCTIONTYPE::IN, 0});
        } else if (*ptr == '[') {
            mInstructions.push_back({INTERPRETERINSTRUCTIONTYPE::LOOP, 0});
        } else if (*ptr == ']') {
            mInstructions.push_back({INTERPRETERINSTRUCTIONTYPE::END, 0});
        }
        if (mIsJPBrainCrash) {
            if (*ptr == '|') {
                mInstructions.push_back({INTERPRETERINSTRUCTIONTYPE::BRAINCRASH_JP_OR, 0});
            } else if (*ptr == '&') {
                mInstructions.push_back({INTERPRETERINSTRUCTIONTYPE::BRAINCRASH_JP_AND, 0});
            } else if (*ptr == '~') {
                mInstructions.push_back({INTERPRETERINSTRUCTIONTYPE::BRAINCRASH_JP_NOT, 0});
            } else if (*ptr == '^') {
                mInstructions.push_back({INTERPRETERINSTRUCTIONTYPE::BRAINCRASH_JP_XOR, 0});
            }

        }
        if (mIsGonextMode) {
            if (*ptr == '#') {
                mInstructions.push_back({INTERPRETERINSTRUCTIONTYPE::GONEXT_BRK, 0});
            }
        }


        ++ptr;
    }

    std::stack<size_t> loopStack{};
    for (size_t i = 0; i < mInstructions.size(); ++i) {
        INTERPRETERINSTRUCTION& n = mInstructions[i];
        if (n.Type == INTERPRETERINSTRUCTIONTYPE::LOOP) {
            loopStack.push(i);
        } else if (n.Type == INTERPRETERINSTRUCTIONTYPE::END) {
            if (loopStack.empty()) return INTERPRETERCOMPILERESULT::NotFoundLoop;
            size_t p = loopStack.top();
            loopStack.pop();

            mInstructions[p].Arg = i;
            mInstructions[i].Arg = p;
        }
    }
    if (!loopStack.empty()) {
        return INTERPRETERCOMPILERESULT::NotFoundEnd;
    }

    return INTERPRETERCOMPILERESULT::OK;
}