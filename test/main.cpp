#include <iostream>
#include "../src/bib.hpp"

int main() {
    bool ok = true;

    // Teste fatorial
    if (factorial(5) != 120) {
        std::cout << "FAIL: factorial(5) expected 120, got " << factorial(5) << std::endl;
        ok = false;
    } else {
        std::cout << "PASS: factorial(5) == 120" << std::endl;
    }

    // Teste fibonacci
    if (fibonacci(10) != 55) {
        std::cout << "FAIL: fibonacci(10) expected 55, got " << fibonacci(10) << std::endl;
        ok = false;
    } else {
        std::cout << "PASS: fibonacci(10) == 55" << std::endl;
    }

    return ok ? 0 : 1;
}
