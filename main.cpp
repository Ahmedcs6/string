#include <cstring>
#include <iostream>
#include <type_traits>
#include <vector>
#define _Timer
#define _AllocationTracing
#include "bench.h"
#include "string.h"
int main()
{
    Timer timer;
    string f = "Ahmed";
    string l = " Mahmoud";
    string full = f + l;
    std::cout << full << std::endl;
}
