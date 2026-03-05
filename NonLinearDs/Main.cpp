#include "RankSystem.h"

// 진입점
int main() 
{
    RankSystem system;
    system.LoadCsv("data.csv");
    system.RunSystem();
    return 0;
}
