#ifndef BUFFER_H
#define BUFFER_H

#include <vector>

struct Buffer
{
    std::size_t size;
    const std::size_t capacity;
    std::vector<char> content;

    explicit Buffer(std::size_t buffer_capacity)
        : size(0), capacity(buffer_capacity), content(capacity)
    {
    }
};

#endif
