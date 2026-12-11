//===========================================================
// main.cpp
// Developer: Betsy, Kadie, Takumi
//
//=========================================================
#include "appForm.h"

int
main(int argc, char** argv)
{
    return Wt::WRun(argc, argv, [](const Wt::WEnvironment& env) {
        return std::make_unique<TodoList>(env);
    });
}
