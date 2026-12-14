#include "core.hpp"
#include INCLUDE_INDEX(app)


int main(int argc, char* argv[]) {
    GONBRAINFUCK app{};
    int iresult = 0;
    iresult = app.ArgsParse(argc, argv);
    if (iresult != 0) return iresult;
    iresult = app.Run();
    if (iresult != 0) return iresult;
    return 0;
}