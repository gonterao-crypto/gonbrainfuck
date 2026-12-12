#include "../core.hpp"
#include "../conf.hpp"
#include <string>

enum class OOKCOMPILERTOKEN : uint8_t {
    Surprised,
    Dot,
    Question
};

enum class OOKCOMPILERRESULT {
    OK,
    InvalidOOKCount,
    InvalidToken,
    UndefinedQQ
};

enum class OOKDECOMPILERRESULT {
    OK
};

class OOKCOMPILER {
    public:
        void Set(const char* ptr);
        void SetBrainfuckCode(const char* ptr);
        void SetGonExtMode(bool mode);
        OOKCOMPILERRESULT Compile();
        OOKDECOMPILERRESULT DeCompile();

        const char* GetBrainfuckCode();
        const char* GetOokCode();
    private:
        std::string mBrainfuckCode{};
        std::string mProgram{};
        bool mIsComment = false;
        bool mIsGonextMode = false;
};

inline const char* GetOOKCOMPILERRESULTStr(OOKCOMPILERRESULT a) {
    switch(a) {
        case OOKCOMPILERRESULT::OK: return "OK";
        case OOKCOMPILERRESULT::InvalidOOKCount: return "InvalidOOKCount";
        case OOKCOMPILERRESULT::InvalidToken: return "InvalidToken";
        case OOKCOMPILERRESULT::UndefinedQQ: return "UndefinedQQ";
    }
}