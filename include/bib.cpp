#include "bib.hpp"

// Implementações simples e testáveis
long factorial(unsigned int n) {
    if (n == 0) return 1;
    long result = 1;
    for (unsigned int i = 1; i <= n; ++i) result *= i;
    return result;
}

unsigned long fibonacci(unsigned int n) {
    if (n == 0) return 0;
    if (n == 1) return 1;
    unsigned long a = 0, b = 1;
    for (unsigned int i = 2; i <= n; ++i) {
        unsigned long tmp = a + b;
        a = b;
        b = tmp;
    }
    return b;
}
