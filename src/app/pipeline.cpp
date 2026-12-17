#include "class.hpp"


void GONBRAINFUCK::CreatePipeLine() {
    INLANGUAGETYPE& in = mRunInfo.InType;
    OUTLANGUAGETYPE& out = mRunInfo.OutType;

    ALLLANGUAGETYPE ina = s_c<ALLLANGUAGETYPE>(in);
    ALLLANGUAGETYPE outa = s_c<ALLLANGUAGETYPE>(out);

    mConverter.SearchPipeLineRoot(ina, outa, mRunInfo.PipeLine);
}