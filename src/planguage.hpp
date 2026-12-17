#pragma once
#include <filesystem>
namespace fs = std::filesystem;

enum class INLANGUAGETYPE {
    BrainFuck = 1,
    JPBrainCrash = 2,
    Ook = 3,
    Blub = 4
};

enum class OUTLANGUAGETYPE {
    BrainFuck = 1,
    JPBrainCrash = 2,
    Ook = 3,
    Blub = 4
};

enum class ALLLANGUAGETYPE {
    BrainFuck = 1,
    JPBrainCrash = 2,
    Ook = 3,
    Blub = 4
};

inline ALLLANGUAGETYPE GetLanguageTypeForExt(fs::path& k) {
    fs::path ext = k.extension();
    if (ext == ".ook") {
        return ALLLANGUAGETYPE::Ook;
    } else if (ext == ".bf") {
        return ALLLANGUAGETYPE::BrainFuck;
    } else if (ext == ".blub") {
        return ALLLANGUAGETYPE::Blub;
    }
    return ALLLANGUAGETYPE::BrainFuck;
}