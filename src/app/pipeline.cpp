#include "class.hpp"


void GONBRAINFUCK::CreatePipeLine() {
    std::vector<CONVERTSTEP>& pipeLine = mRunInfo.PipeLine;

    INLANGUAGETYPE& in = mRunInfo.InType;
    OUTLANGUAGETYPE& out = mRunInfo.OutType;

    ALLLANGUAGETYPE&& ina = s_c<ALLLANGUAGETYPE>(in);
    ALLLANGUAGETYPE&& outa = s_c<ALLLANGUAGETYPE>(out);

    pipeLine.clear();

    if (ina == outa) {
        return;
    }
    if (ina != ALLLANGUAGETYPE::BrainFuck) {
        if (ina == ALLLANGUAGETYPE::Blub) {
            pipeLine.push_back({CONVERTSTEPTYPE::Compile, ina, ALLLANGUAGETYPE::Ook, ""});
            pipeLine.push_back({CONVERTSTEPTYPE::Compile, ALLLANGUAGETYPE::Ook, ALLLANGUAGETYPE::BrainFuck, ""});
        } else {
            pipeLine.push_back({CONVERTSTEPTYPE::Compile, ina, ALLLANGUAGETYPE::BrainFuck, ""});
        }
    }
    if (outa != ALLLANGUAGETYPE::BrainFuck) {
        if (outa == ALLLANGUAGETYPE::Blub) {
            pipeLine.push_back({CONVERTSTEPTYPE::Decompile, ALLLANGUAGETYPE::BrainFuck, ALLLANGUAGETYPE::Ook, ""});
            pipeLine.push_back({CONVERTSTEPTYPE::Decompile, ALLLANGUAGETYPE::Ook, ALLLANGUAGETYPE::Blub, ""});
        } else {
            pipeLine.push_back({CONVERTSTEPTYPE::Decompile, ALLLANGUAGETYPE::BrainFuck, outa, ""});
        }
    } // TASK: BFSを使用したパイプライン構築
}