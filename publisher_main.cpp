#include "SharedMemoryManager.h"
#include <iostream>

int main()
{
    SharedMemoryManager shm;

    if (!shm.Create("/middleware"))
    {
        std::cout << "Create failed\n";
        return 1;
    }

    while (true)
    {
        std::string topic;
        std::string value;

        std::cout << "Topic: ";
        std::cin >> topic;

        std::cout << "Value: ";
        std::cin >> value;

        Message msg(
            topic.c_str(),
            value.c_str());

        shm.Write(msg);
    }

    return 0;
}