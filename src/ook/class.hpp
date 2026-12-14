#include "../core.hpp"
#include "../conf.hpp"
#include <string>

enum class OOKCOMPILERTOKEN : uint8_t {
    Surprised,
    Dot,
    Question
};

class OOKCOMPILER {
    public:
        void Set(const char* ptr);
        void SetBrainfuckCode(const char* ptr);
        void SetGonExtMode(bool mode);
        COMPILERRESULT Compile();
        DECOMPILERRESULT DeCompile();

        const char* GetBrainfuckCode();
        const char* GetOokCode();
    private:
        std::string mBrainfuckCode{};
        std::string mProgram{};
        bool mIsComment = false;
        bool mIsGonextMode = false;
};
