#include "../core.hpp"
#include "../conf.hpp"
#include <ios>

struct INTERPRETERTAPECELL {
    uint8_t Data = 0;
};

enum class INTERPRETERCOMPILERESULT {
    OK,
    NotFoundLoop,
    NotFoundEnd,
};

enum class INTERPRETERINSTRUCTIONTYPE {
    PTRINC,
    PTRDEC,
    INC,
    DEC,
    OUT,
    IN,
    LOOP,
    END,

    BRAINCRASH_JP_OR,
    BRAINCRASH_JP_AND,
    BRAINCRASH_JP_XOR,
    BRAINCRASH_JP_NOT,

    GONEXT_BRK
};

struct INTERPRETERINSTRUCTION {
    INTERPRETERINSTRUCTIONTYPE Type;
    size_t Arg;
};

class BRAINFUCKINTERPRETER;

struct INTERPRETERBRKINFO {
    size_t PC;
    size_t Ptr;
    size_t PtrValue;
    BRAINFUCKINTERPRETER* InterpreterPtr;
};

class BRAINFUCKINTERPRETER {
    public:
        void Set(const char* text);
        void Init();
        void Start();
        void SetOutStream(std::ostream* pStream);
        void SetInStream(std::istream* pStream);
        void SetJPBrainCrashMode(bool flag);
        void SetGonExtMode(bool flag);
        void SetIn255Mode(bool flag);
        uint8_t GetCell(size_t Address);
        void SetHandler(bool (*BRKFunc)(INTERPRETERBRKINFO info));

        INTERPRETERCOMPILERESULT Compile();
    private:
        INTERPRETERTAPECELL NowCellRead();
        INTERPRETERTAPECELL NextCellRead();
        void NowCellWrite(uint8_t data);
        const char* mProgram = nullptr;
        std::vector<INTERPRETERTAPECELL> mCells{};
        std::vector<INTERPRETERINSTRUCTION> mInstructions{};
        size_t mPc = 0;
        size_t mPtr = 0;
        bool mIsIn255Mode = false;
        bool mIsJPBrainCrash = false;
        bool mIsGonextMode = false;

        bool (*mBRKFunc)(INTERPRETERBRKINFO info);

        std::ostream* mpOutStream = nullptr;
        std::istream* mpInStream = nullptr;
};
