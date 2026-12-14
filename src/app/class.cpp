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
        if (!ifs.is_open()) { return 1; } // TASK: エラーメッセージ

        std::string t{};
        while (std::getline(ifs, t)) {
            NowCode += t;
            NowCode += '\n';
        }
    }


    for (int i = 0; i < mRunInfo.PipeLine.size(); ++i) {
        CONVERTSTEP& nowPipeLineStep = mRunInfo.PipeLine[i];
        if (nowPipeLineStep.NowLanguage == ALLLANGUAGETYPE::Ook) {
            if (nowPipeLineStep.ToLanguage == ALLLANGUAGETYPE::BrainFuck) {
                OOKCOMPILER ookCompiler{};
                ookCompiler.Set(NowCode.c_str());
                OOKCOMPILERRESULT r = ookCompiler.Compile();
                if (r != OOKCOMPILERRESULT::OK) { return 1; } // TASK: エラーメッセージ
                NowCode = ookCompiler.GetBrainfuckCode();
            }
        }
        if (nowPipeLineStep.NowLanguage == ALLLANGUAGETYPE::BrainFuck) {
            if (nowPipeLineStep.ToLanguage == ALLLANGUAGETYPE::Ook) {
                OOKCOMPILER ookCompiler{};
                ookCompiler.SetBrainfuckCode(NowCode.c_str());
                OOKDECOMPILERRESULT r = ookCompiler.DeCompile();
                if (r != OOKDECOMPILERRESULT::OK) { return 1; } // TASK: エラーメッセージ
                NowCode = ookCompiler.GetOokCode();
            }
        }
    }

    if (mRunInfo.RunMode == RUNMODE::Convert || mRunInfo.RunMode == RUNMODE::ConvertRun) {
        if (mRunInfo.OutMode == OUTFCMODE::Console) {
            std::cout << NowCode << std::endl;
        } else if (mRunInfo.OutMode == OUTFCMODE::File) {
            std::ofstream ofs(mRunInfo.OutFilepath);
            if (!ofs.is_open()) { return 1; } // TASK: エラーメッセージ
            ofs << NowCode << std::endl;
        }
    }

    if (mRunInfo.RunMode == RUNMODE::Run || mRunInfo.RunMode == RUNMODE::ConvertRun) {
        BRAINFUCKINTERPRETER interpreter{};
        interpreter.Set(NowCode.c_str());
        interpreter.SetOutStream(&(std::cout));
        interpreter.SetInStream(&(std::cin));
        interpreter.Init();
        INTERPRETERCOMPILERESULT r2 = interpreter.Compile();
        if (r2 == INTERPRETERCOMPILERESULT::OK) { // TASK: エラーメッセージ
            interpreter.SetHandler(brkhandler);
            interpreter.Start();
        }

    }





    
    /*
    
    
    OOKCOMPILER ookcompilersub{};
    ookcompilersub.SetBrainfuckCode("++++++++[>++++[>++>+++>+++>+<<<<-]>+>+>->>+[<]<-]>>.>---.+++++++..+++.>>.<-.<.+++.------.--------.>>+.>++.#");
    ookcompilersub.SetGonExtMode(true);
    OOKDECOMPILERRESULT der = ookcompilersub.DeCompile();
    if (!(der == OOKDECOMPILERRESULT::OK)) return 0;

    OOKCOMPILER ookcompiler{};
    const char* ookHelloWorld = ookcompilersub.GetOokCode();
    ookcompiler.SetGonExtMode(true);
;
    
    std::cout << ookHelloWorld << std::endl;


    ookcompiler.Set(ookHelloWorld);
    OOKCOMPILERRESULT r = ookcompiler.Compile();
    if (r == OOKCOMPILERRESULT::OK) {
        BRAINFUCKINTERPRETER interpreter{};
        interpreter.Set(ookcompiler.GetBrainfuckCode());
        std::cout << ookcompiler.GetBrainfuckCode() << std::endl;
        // interpreter.Set("++++++++[>++++[>++>+++>+++>+<<<<-]>+>+>->>+[<]<-]>>.>---.+++++++..+++.>>.<-.<.+++.------.--------.>>+.>++.");
        interpreter.SetOutStream(&(std::cout));
        interpreter.SetInStream(&(std::cin));
        interpreter.Init();
        interpreter.SetGonExtMode(true);
        INTERPRETERCOMPILERESULT r2 = interpreter.Compile();
        if (r2 == INTERPRETERCOMPILERESULT::OK) {
            interpreter.SetHandler(brkhandler);
            interpreter.Start();
        }
    } else {
        std::cout << GetOOKCOMPILERRESULTStr(r) << std::endl;
    }
    */
    return 0;
}