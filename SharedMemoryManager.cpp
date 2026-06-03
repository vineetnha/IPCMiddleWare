#include "SharedMemoryManager.h"

#include <fcntl.h>
#include <sys/mman.h>
#include <unistd.h>
#include <iostream>

SharedMemoryManager::SharedMemoryManager()
    : m_fd(-1),
      m_sharedData(nullptr)
{
}

SharedMemoryManager::~SharedMemoryManager()
{
    if (m_sharedData)
    {
        munmap(m_sharedData, sizeof(Message));
    }

    if (m_fd != -1)
    {
        close(m_fd);
    }
}

bool SharedMemoryManager::Create(const char* name)
{
    m_fd =
        shm_open(
            name,
            O_CREAT | O_RDWR,
            0666);

    if (m_fd < 0)
        return false;

    ftruncate(
        m_fd,
        sizeof(Message));

    void* ptr =
        mmap(
            nullptr,
            sizeof(Message),
            PROT_READ | PROT_WRITE,
            MAP_SHARED,
            m_fd,
            0);

    if (ptr == MAP_FAILED)
        return false;

    m_sharedData =
        static_cast<Message*>(ptr);

    return true;
}

bool SharedMemoryManager::Open(const char* name)
{
    m_fd =
        shm_open(
            name,
            O_RDWR,
            0666);

    if (m_fd < 0)
        return false;

    void* ptr =
        mmap(
            nullptr,
            sizeof(Message),
            PROT_READ | PROT_WRITE,
            MAP_SHARED,
            m_fd,
            0);

    if (ptr == MAP_FAILED)
        return false;

    m_sharedData =
        static_cast<Message*>(ptr);

    return true;
}

void SharedMemoryManager::Write(
    const Message& msg)
{
    *m_sharedData = msg;
}

Message SharedMemoryManager::Read()
{
    return *m_sharedData;
}