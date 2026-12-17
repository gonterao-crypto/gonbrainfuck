#include "../class.hpp"

CONVERTRESULT APPCONVERTER::BFToOok(const std::string& Str, std::string& Out) {
    Out = "";

    for (int i = 0; i < Str.length(); ++i) {
        const char& a = Str[i];
        if (a == '>') {
            Out += "Ook. Ook? ";
        } else if (a == '<') {
            Out += "Ook? Ook. ";
        } else if (a == '+') {
            Out += "Ook. Ook. ";
        } else if (a == '-') {
            Out += "Ook! Ook! ";
        } else if (a == ',') {
            Out += "Ook. Ook! ";
        } else if (a == '.') {
            Out += "Ook! Ook. ";
        } else if (a == '[') {
            Out += "Ook! Ook? ";
        } else if (a == ']') {
            Out += "Ook? Ook! ";
        } else {
            if (mIsGonExtMode) {
                if (a == '#') {
                    Out += "Ook? Ook? ";
                }
            }
        }
    }

    return CONVERTRESULT::OK;
}