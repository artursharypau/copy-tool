#ifndef CIRCULAR_BUFFER_POOL_H
#define CIRCULAR_BUFFER_POOL_H

#include <vector>

#include "Buffer.h"

class CircularBufferPool
{
public:
    CircularBufferPool(std::size_t pool_capacity, std::size_t buffer_capacity);

    void pop_front();
    void move_next();

    Buffer& front()
    {
        return _pool[_read_index];
    }

    Buffer& acquire()
    {
        return _pool[_write_index];
    }

    bool is_empty() const
    {
        return _pool_size == 0;
    }

    bool is_full() const
    {
        return _pool_size == _pool_capacity;
    }

private:
    std::size_t _pool_capacity;
    std::size_t _pool_size;
    std::size_t _write_index;
    std::size_t _read_index;
    std::vector<Buffer> _pool;
};

#endif
