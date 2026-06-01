#pragma once

#include <cstring>

constexpr size_t TOPIC_SIZE = 64;
constexpr size_t PAYLOAD_SIZE = 256;

struct Message
{
    char topic[TOPIC_SIZE];
    char payload[PAYLOAD_SIZE];

    Message()
    {
        memset(topic, 0, sizeof(topic));
        memset(payload, 0, sizeof(payload));
    }

    Message(const char* t, const char* p)
    {
        strncpy(topic, t, TOPIC_SIZE - 1);
        strncpy(payload, p, PAYLOAD_SIZE - 1);
    }
};