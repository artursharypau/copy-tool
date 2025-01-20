#ifndef BUFFER_H
#define BUFFER_H

#include <vector>

struct Buffer
{
    explicit Buffer(std::size_t capacity)
        : _content(capacity), _size(0)
    {
    }

    std::size_t get_size() const noexcept
    {
        return _size;
    }

    void set_size(std::size_t new_size) noexcept
    {
        _size = new_size;
    }

    std::size_t get_capacity() const noexcept
    {
        return _content.capacity();
    }

    char* get_data() noexcept
    {
        return _content.data();
    }

private:
    std::vector<char> _content;
    std::size_t _size;
};

#endif
