#include "class.hpp"


OOKCOMPILERRESULT OOKCOMPILER::Compile() {
    std::vector<OOKCOMPILERTOKEN> tokens{};

    std::string buffer{};
    const char* ptr = mProgram.c_str();
    while (true) {
        const char& n = *ptr;
        bool isSepa = false;
        if (n == ' ') {
            isSepa = true;
        } else if (n == '\t') {
            isSepa = true;
        } else if (n == '\n') {
            isSepa = true;
        } else if (n == '\r') {
            isSepa = true;
        } else if (n == '\0') {
            isSepa = true;
        }
        if (isSepa) {
            if (!buffer.empty()) {
                if (buffer == "Ook.") {
                    tokens.push_back(OOKCOMPILERTOKEN::Dot);
                } else if (buffer == "Ook!") {
                    tokens.push_back(OOKCOMPILERTOKEN::Surprised);
                } else if (buffer == "Ook?") {
                    tokens.push_back(OOKCOMPILERTOKEN::Question);
                } else {
                    if (!mIsComment) {
                        return OOKCOMPILERRESULT::InvalidToken;
                    }
                }
                buffer = "";
            }
            if (n == '\0') {
                break;
            }
        } else {
            buffer += n;
        }
        ++ptr;
    }



    if (tokens.size() % 2 != 0) {
        return OOKCOMPILERRESULT::InvalidOOKCount;
    }

    mBrainfuckCode = "";

    for (int i = 0; i < tokens.size(); i += 2) {
        OOKCOMPILERTOKEN& f = tokens[i];
        OOKCOMPILERTOKEN& n = tokens[i + 1];
        if (f == OOKCOMPILERTOKEN::Dot) {
            if (n == OOKCOMPILERTOKEN::Question) mBrainfuckCode += '>';
            if (n == OOKCOMPILERTOKEN::Dot) mBrainfuckCode += '+';
            if (n == OOKCOMPILERTOKEN::Surprised) mBrainfuckCode += ',';
        }
        if (f == OOKCOMPILERTOKEN::Question) {
            if (n == OOKCOMPILERTOKEN::Question) {
                if (mIsGonextMode) {
                    mBrainfuckCode += '#';
                } else {
                    return OOKCOMPILERRESULT::UndefinedQQ;
                }
            };
            if (n == OOKCOMPILERTOKEN::Dot) mBrainfuckCode += '<';
            if (n == OOKCOMPILERTOKEN::Surprised) mBrainfuckCode += ']';
        }
        if (f == OOKCOMPILERTOKEN::Surprised) {
            if (n == OOKCOMPILERTOKEN::Question) mBrainfuckCode += '[';
            if (n == OOKCOMPILERTOKEN::Dot) mBrainfuckCode += '.';
            if (n == OOKCOMPILERTOKEN::Surprised) mBrainfuckCode += '-';
        }
    }

    return OOKCOMPILERRESULT::OK;
}