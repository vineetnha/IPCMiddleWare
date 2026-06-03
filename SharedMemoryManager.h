#pragma once

#include "Message.h"

class SharedMemoryManager
{
public:

    SharedMemoryManager();

    ~SharedMemoryManager();

    bool Create(const char* name);

    bool Open(const char* name);

    void Write(const Message& msg);

    Message Read();

private:

    int m_fd;

    Message* m_sharedData;
};