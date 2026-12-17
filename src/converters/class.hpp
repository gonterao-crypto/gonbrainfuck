#pragma once
#include "../core.hpp"
#include "../planguage.hpp"
#include "types.hpp"
#include <queue>

struct APPCONVERTERNODE {
    ALLLANGUAGETYPE In = ALLLANGUAGETYPE::BrainFuck;
    ALLLANGUAGETYPE Out = ALLLANGUAGETYPE::BrainFuck;
    F_CONVERTFUNC Func = nullptr;
};

class APPCONVERTER {
    public:
        APPCONVERTER();

        CONVERTRESULT BFToOok(const std::string& Str, std::string& Out);
        CONVERTRESULT OokToBF(const std::string& Str, std::string& Out);
        CONVERTRESULT OokToBlub(const std::string& Str, std::string& Out);
        CONVERTRESULT BlubToOok(const std::string& Str, std::string& Out);

        bool SearchPipeLineRoot(ALLLANGUAGETYPE Start, ALLLANGUAGETYPE End, std::vector<CONVERTSTEP>& Out);
    private:
        size_t SearchPipeLineNode(ALLLANGUAGETYPE Start, ALLLANGUAGETYPE End);
        void SearchPipeLineNodeStart(ALLLANGUAGETYPE Start, std::vector<size_t>& Out);
        void SearchPipeLineNodeStart(ALLLANGUAGETYPE Start, std::queue<size_t>& Out);
        std::vector<APPCONVERTERNODE> mNodes;
        bool mIsGonExtMode = false;
        bool mIsComment = false;

        inline static constexpr const size_t cNotFoundValue = 0xFFFFFFFFFFFFFFFF;
        inline static constexpr const size_t cNotVisitedValue = 0xFFFFFFFFFFFFFFFF;
        inline static constexpr const size_t cFirstParentValue = 0xFFFFFFFFFFFFFFFE;
};