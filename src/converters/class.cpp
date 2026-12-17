#include "class.hpp"
#include <algorithm>

APPCONVERTER::APPCONVERTER() {
    mNodes.emplace_back(ALLLANGUAGETYPE::BrainFuck, ALLLANGUAGETYPE::Ook, &APPCONVERTER::BFToOok);
    mNodes.emplace_back(ALLLANGUAGETYPE::Ook, ALLLANGUAGETYPE::BrainFuck, &APPCONVERTER::OokToBF);
    mNodes.emplace_back(ALLLANGUAGETYPE::Ook, ALLLANGUAGETYPE::Blub, &APPCONVERTER::OokToBlub);
    mNodes.emplace_back(ALLLANGUAGETYPE::Blub, ALLLANGUAGETYPE::Ook, &APPCONVERTER::BlubToOok);
}


size_t APPCONVERTER::SearchPipeLineNode(ALLLANGUAGETYPE Start, ALLLANGUAGETYPE End) {
    for (size_t i = 0; i < mNodes.size(); ++i) {
        APPCONVERTERNODE& t = mNodes[i];
        if (t.In == Start) {
            if (t.Out == End) {
                return i;
            }
        }
    }
    return cNotFoundValue;
}




void APPCONVERTER::SearchPipeLineNodeStart(ALLLANGUAGETYPE Start, std::vector<size_t>& Out) {
    for (size_t i = 0; i < mNodes.size(); ++i) {
        APPCONVERTERNODE& t = mNodes[i];
        if (t.In == Start) {
            Out.push_back(i);
        }
    }
}

void APPCONVERTER::SearchPipeLineNodeStart(ALLLANGUAGETYPE Start, std::queue<size_t>& Out) {
    for (size_t i = 0; i < mNodes.size(); ++i) {
        APPCONVERTERNODE& t = mNodes[i];
        if (t.In == Start) {
            Out.push(i);
        }
    }
}




bool APPCONVERTER::SearchPipeLineRoot(ALLLANGUAGETYPE Start, ALLLANGUAGETYPE End, std::vector<CONVERTSTEP>& Out) {
    std::queue<size_t> queue{};
    std::vector<size_t> parent{};

    parent.assign(mNodes.size(), cNotVisitedValue);




    SearchPipeLineNodeStart(Start, queue);
    size_t h = cNotFoundValue;
    while (!queue.empty()) {
        size_t k = queue.front();
        queue.pop();

        if (parent[k] == cNotVisitedValue) {
            parent[k] = cFirstParentValue;
        }


        if (mNodes[k].Out == End) {
            h = k;
            break;
        }

        
        std::vector<size_t> t{};
        SearchPipeLineNodeStart(mNodes[k].Out, t);
        for (size_t i = 0; i < t.size(); ++i) {
            size_t value = t[i];
            if (parent[value] == cNotVisitedValue) {
                parent[value] = k;
                queue.push(value);
                if (parent[k] == cNotVisitedValue) {
                    parent[k] = cFirstParentValue;
                }
            }
        }
    }
    
    if (h == cNotFoundValue) { return false; }
    size_t now = h;
    while (cFirstParentValue != now) {
        Out.push_back({mNodes[now].Func});
        now = parent[now];
    }

    std::reverse(Out.begin(), Out.end());



    return true;
}