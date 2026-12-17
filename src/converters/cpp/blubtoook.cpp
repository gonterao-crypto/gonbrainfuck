#include "../class.hpp"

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

CONVERTRESULT APPCONVERTER::BlubToOok(const std::string& Str, std::string& Out) {
    Out.clear();

    std::string buffer = "";
    for (int i = 0; i < Str.length(); ++i) {
        char n = Str[i];
        if (IsBlubCode(n)) {
            buffer += n;
        }
        if (buffer.length() >= 5) {
            if (buffer == "Blub!") {
                Out += "Ook! ";
            } else if (buffer == "Blub?") {
                Out += "Ook? ";
            } else if (buffer == "Blub.") {
                Out += "Ook. ";
            }
            buffer = "";
        }
    }

    return CONVERTRESULT::OK;
}