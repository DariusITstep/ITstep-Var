#include <iostream>
#include "Var.h"

int main() {

    // INT
    Var a = 10;
    Var b = 5;

    std::cout << "INT:\n";
    (a + b).show();
    std::cout << "\n";
    (a - b).show();
    std::cout << "\n";
    (a * b).show();
    std::cout << "\n";
    (a / b).show();
    std::cout << "\n\n";


    // DOUBLE
    Var x = 10.5;
    Var y = 2.5;

    std::cout << "DOUBLE:\n";
    (x + y).show();
    std::cout << "\n";
    (x - y).show();
    std::cout << "\n";
    (x * y).show();
    std::cout << "\n";
    (x / y).show();
    std::cout << "\n\n";


    // STRING
    Var s1 = "Microsoft";
    Var s2 = "Windows";

    std::cout << "STRING:\n";
    (s1 + s2).show();   std::cout << "\n";
    (s1 * s2).show();   std::cout << "\n";
    (s1 / s2).show();   std::cout << "\n\n";


    // EMPTY
    Var e;

    std::cout << "EMPTY:\n";
    (e + a).show(); std::cout << "\n";
    (a + e).show(); std::cout << "\n";
    (e * s1).show(); std::cout << "\n\n";


    // ASSIGNMENT
    Var z;
    z = 100;
    z.show();
    std::cout << "\n";

    z = "Hello";
    z.show();
    std::cout << "\n";

    z = 3.14;
    z.show();
    std::cout << "\n\n";


    // COMPARISON
    std::cout << "COMPARE:\n";
    std::cout << (Var(10) == Var(10)) << "\n";
    std::cout << (Var(10) != Var(5)) << "\n";
    std::cout << (Var("abc") == Var("abc")) << "\n";
    std::cout << (Var("abc") != Var("xyz")) << "\n";

    return 0;
}