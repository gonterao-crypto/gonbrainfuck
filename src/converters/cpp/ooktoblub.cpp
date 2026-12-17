#include "../class.hpp"

bool IsOokCode(char b) {
    if (b == 'O') { return true; }
    if (b == 'o') { return true; }
    if (b == 'k') { return true; }
    if (b == '!') { return true; }
    if (b == '?') { return true; }
    if (b == '.') { return true; }
    return false;
}

CONVERTRESULT APPCONVERTER::OokToBlub(const std::string& Str, std::string& Out) {
    Out.clear();

    std::string buffer = "";
    for (int i = 0; i < Str.length(); ++i) {
        char n = Str[i];
        if (IsOokCode(n)) {
            buffer += n;
        }
        if (buffer.length() >= 4) {
            if (buffer == "Ook!") {
                Out += "Blub! ";
            } else if (buffer == "Ook?") {
                Out += "Blub? ";
            } else if (buffer == "Ook.") {
                Out += "Blub. ";
            }
            buffer = "";
        }
    }

    return CONVERTRESULT::OK;
}