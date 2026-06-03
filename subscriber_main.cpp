#include "SharedMemoryManager.h"

#include <iostream>
#include <thread>
#include <chrono>

int main()
{
    SharedMemoryManager shm;

    if (!shm.Open("/middleware"))
    {
        std::cout << "Open failed\n";
        return 1;
    }

    while (true)
    {
        Message msg =
            shm.Read();

        std::cout
            << "Topic: "
            << msg.topic
            << " Value: "
            << msg.payload
            << std::endl;

        std::this_thread::sleep_for(
            std::chrono::seconds(1));
    }

    return 0;
}