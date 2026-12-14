#include "helper.hpp"
#include <iostream>

ALLLANGUAGETYPE GetLanguageTypeForExt(fs::path& k) {
    fs::path ext = k.extension();
    if (ext == ".ook") {
        return ALLLANGUAGETYPE::Ook;
    } else if (ext == ".bf") {
        return ALLLANGUAGETYPE::BrainFuck;
    }
    return ALLLANGUAGETYPE::BrainFuck;
}
