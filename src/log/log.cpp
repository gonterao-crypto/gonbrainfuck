#include "log.hpp"

#include <iostream>
#include <gonconsolecolor.hpp>

void GConsoleOut(const std::string& a) {
    std::cout << gon::CCOLOR_GREEN << "GonBrainFuck: " << gon::CCOLOR_DEFAULT << a << std::endl;
}

void GConsoleError(const std::string& a) {
    std::cerr << gon::CDECO_HIGH << gon::CCOLOR_GREEN << "GonBrainFuck: " << gon::CDC_DEFAULT << a << std::endl;
}