#include "class.hpp"
#include <iostream>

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

    std::string* inCodePtr = &mRunInfo.InCode;

    

    std::string& inCode = *inCodePtr;
std::cout << inCode << std::endl;




    
    /*
    
    
    OOKCOMPILER ookcompilersub{};
    ookcompilersub.SetBrainfuckCode("++++++++[>++++[>++>+++>+++>+<<<<-]>+>+>->>+[<]<-]>>.>---.+++++++..+++.>>.<-.<.+++.------.--------.>>+.>++.#");
    ookcompilersub.SetGonExtMode(true);
    OOKDECOMPILERRESULT der = ookcompilersub.DeCompile();
    if (!(der == OOKDECOMPILERRESULT::OK)) return 0;

    OOKCOMPILER ookcompiler{};
    const char* ookHelloWorld = ookcompilersub.GetOokCode();
    ookcompiler.SetGonExtMode(true);

    "Ook. Ook. Ook. Ook. Ook. Ook. Ook. Ook. Ook. Ook. Ook. Ook. Ook. Ook. Ook. Ook. "
    "Ook! Ook? Ook. Ook? Ook. Ook. Ook. Ook. Ook. Ook. Ook. Ook. Ook! Ook? Ook. Ook? "
    "Ook. Ook. Ook. Ook. Ook. Ook? Ook. Ook. Ook. Ook. Ook. Ook. Ook. Ook? Ook. Ook. "
    "Ook. Ook. Ook. Ook. Ook. Ook? Ook. Ook. Ook? Ook. Ook? Ook. Ook? Ook. Ook? Ook. "
    "Ook! Ook! Ook? Ook! Ook. Ook? Ook. Ook. Ook. Ook? Ook. Ook. Ook. Ook? Ook! Ook! "
    "Ook. Ook? Ook. Ook? Ook. Ook. Ook! Ook? Ook? Ook. Ook? Ook! Ook? Ook. Ook! Ook! "
    "Ook? Ook! Ook. Ook? Ook. Ook? Ook! Ook. Ook. Ook? Ook! Ook! Ook! Ook! Ook! Ook! "
    "Ook! Ook. Ook. Ook. Ook. Ook. Ook. Ook. Ook. Ook. Ook. Ook. Ook. Ook. Ook. Ook. "
    "Ook! Ook. Ook! Ook. Ook. Ook. Ook. Ook. Ook. Ook. Ook! Ook. Ook. Ook? Ook. Ook? "
    "Ook! Ook. Ook? Ook. Ook! Ook! Ook! Ook. Ook? Ook. Ook! Ook. Ook. Ook. Ook. Ook. "
    "Ook. Ook. Ook! Ook. Ook! Ook! Ook! Ook! Ook! Ook! Ook! Ook! Ook! Ook! Ook! Ook! "
    "Ook! Ook. Ook! Ook! Ook! Ook! Ook! Ook! Ook! Ook! Ook! Ook! Ook! Ook! Ook! Ook! "
    "Ook! Ook! Ook! Ook. Ook. Ook? Ook. Ook? Ook. Ook. Ook! Ook. Ook. Ook? Ook. Ook. "
    "Ook. Ook. Ook! Ook. ";
    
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