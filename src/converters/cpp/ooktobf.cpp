#include "../class.hpp"

enum class OOKCONVERTERTOKEN : uint8_t {
    Surprised,
    Dot,
    Question
};

CONVERTRESULT APPCONVERTER::OokToBF(const std::string& Str, std::string& Out) {

    std::vector<OOKCONVERTERTOKEN> tokens{};

    std::string buffer{};
    const char* ptr = Str.c_str();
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
                    tokens.push_back(OOKCONVERTERTOKEN::Dot);
                } else if (buffer == "Ook!") {
                    tokens.push_back(OOKCONVERTERTOKEN::Surprised);
                } else if (buffer == "Ook?") {
                    tokens.push_back(OOKCONVERTERTOKEN::Question);
                } else {
                    if (!mIsComment) {
                        return CONVERTRESULT::InvalidToken;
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
        return CONVERTRESULT::InvalidTokenCount;
    }

    Out = "";

    for (int i = 0; i < tokens.size(); i += 2) {
        OOKCONVERTERTOKEN& f = tokens[i];
        OOKCONVERTERTOKEN& n = tokens[i + 1];
        if (f == OOKCONVERTERTOKEN::Dot) {
            if (n == OOKCONVERTERTOKEN::Question) Out += '>';
            if (n == OOKCONVERTERTOKEN::Dot) Out += '+';
            if (n == OOKCONVERTERTOKEN::Surprised) Out += ',';
        }
        if (f == OOKCONVERTERTOKEN::Question) {
            if (n == OOKCONVERTERTOKEN::Question) {
                if (mIsGonExtMode) {
                    Out += '#';
                } else {
                    return CONVERTRESULT::UndefinedToken;
                }
            };
            if (n == OOKCONVERTERTOKEN::Dot) Out += '<';
            if (n == OOKCONVERTERTOKEN::Surprised) Out += ']';
        }
        if (f == OOKCONVERTERTOKEN::Surprised) {
            if (n == OOKCONVERTERTOKEN::Question) Out += '[';
            if (n == OOKCONVERTERTOKEN::Dot) Out += '.';
            if (n == OOKCONVERTERTOKEN::Surprised) Out += '-';
        }
    }
    
    return CONVERTRESULT::OK;
}