#include <iostream>
#include <vector>
#include <map>
#include "my_allocator.h"

int main()
{
    std::map<int, int, std::less<int>, MyAllocator<std::pair<const int, int>, 10>> my_map;

    for (int i = 0; i < 10; ++i)
    {
        my_map[i] = i * 10;
    }

    for (const auto &item : my_map)
    {
        std::cout << item.first << " -> " << item.second << "\n";
    }

    try
    {
        my_map[10] = 100;
    }
    catch (const std::bad_alloc &)
    {
        std::cout << "Ошибка: превышен лимит в 10 элементов!\n";
    }

    return 0;
}
