#include <iostream>
#define _Timer
#define _AllocationTracing
#include "bench.h"
#include "string.h"
int main()
{
    Timer timer;
    cu::string f = "Ahmed";
    cu::string l = " Mahmoud";
    cu::string full = f + l;
    std::cout << full << std::endl;
}
