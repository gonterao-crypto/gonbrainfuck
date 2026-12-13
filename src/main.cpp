#include "core.hpp"
#include INCLUDE_INDEX(app)


int main(int argc, char* argv[]) {
    GONBRAINFUCK app{};
    app.run();
    return 0;
}