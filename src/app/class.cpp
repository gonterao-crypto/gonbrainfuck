#include "class.hpp"
#include <iostream>
#include <fstream>



bool brkhandler(INTERPRETERBRKINFO info) {
    std::cout << "<<Break POINT>>" << std::endl;
    std::cout << "p: " << info.Ptr << " p.value: " << info.PtrValue << " pc: " << info.PC << std::endl;
    std::cout << "view address: ";
    size_t a;
    std::cin >> a;
    std::cout << "value:" << s_c<uint32_t>(info.InterpreterPtr->GetCell(a)) << std::endl;
    return true;
}

int GONBRAINFUCK::Run() {
    if (!mRunInfo.IsRun) return 0;

    CreatePipeLine();

    std::string NowCode{};
    if (mRunInfo.InMode == INFCMODE::InlineCode) {
        NowCode = mRunInfo.InCode;
    } else if (mRunInfo.InMode == INFCMODE::File) {
        std::ifstream ifs(mRunInfo.InFilepath);
        if (!ifs.is_open()) {
            GConsoleError("Not File Open at");
            GConsoleError(mRunInfo.InFilepath);
            return 1;
        }

        std::string t{};
        while (std::getline(ifs, t)) {
            NowCode += t;
            NowCode += '\n';
        }
    }


    std::string b = "";
    for (int i = 0; i < mRunInfo.PipeLine.size(); ++i) {
        const CONVERTSTEP& nowPipeLineStep = mRunInfo.PipeLine[i];
        b.clear();
        CONVERTRESULT res = ( mConverter.*(nowPipeLineStep.Func))(NowCode, b);
        std::swap(NowCode, b);
        if (res != CONVERTRESULT::OK) {
            GConsoleError( GetConvertResultStr(res) );
            return 1;
        }
    }

    if (mRunInfo.RunMode == RUNMODE::Convert || mRunInfo.RunMode == RUNMODE::ConvertRun) {
        if (mRunInfo.OutMode == OUTFCMODE::Console) {
            std::cout << NowCode << std::endl;
        } else if (mRunInfo.OutMode == OUTFCMODE::File) {
            std::ofstream ofs(mRunInfo.OutFilepath);
            if (!ofs.is_open()) {
                GConsoleError("Not File Open at");
                GConsoleError(mRunInfo.OutFilepath);
                return 1;
            }
            ofs << NowCode << std::endl;
        }
    }

    if (mRunInfo.RunMode == RUNMODE::Run || mRunInfo.RunMode == RUNMODE::ConvertRun) {
        BRAINFUCKINTERPRETER interpreter{};
        interpreter.Set(NowCode.c_str());
        interpreter.SetOutStream(&(std::cout));
        interpreter.SetInStream(&(std::cin));
        interpreter.Init();
        COMPILERRESULT cr = interpreter.Compile();
        if (cr == COMPILERRESULT::OK) {
            interpreter.SetHandler(brkhandler);
            interpreter.Start();
        } else {
            GConsoleError( GetCOMPILERRESULTStr(cr) );
        }
    }
    return 0;
}