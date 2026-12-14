#pragma once

#include "types.hpp"

ALLLANGUAGETYPE GetLanguageTypeForExt(fs::path& k);

template <typename T>
void SetLanguagetype(const std::string_view paths, T& IOtype) {
    fs::path path = paths;
    ALLLANGUAGETYPE pathlanguage = GetLanguageTypeForExt(path);
    if (pathlanguage == ALLLANGUAGETYPE::BrainFuck) {
        IOtype = T::BrainFuck;
    } else if (pathlanguage == ALLLANGUAGETYPE::Ook) {
        IOtype = T::Ook;
    } else if (pathlanguage == ALLLANGUAGETYPE::Blub) {
        IOtype = T::Blub;
    }
}