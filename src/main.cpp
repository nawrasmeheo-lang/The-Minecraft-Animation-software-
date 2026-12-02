#include "app/Application.h"

#include <exception>
#include <iostream>

int main() {
    try {
        mca::Application app;
        return app.run();
    } catch (const std::exception& error) {
        std::cerr << "Fatal application error: " << error.what() << '\\n';
        return 1;
    }
}
