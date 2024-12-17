#include "CircularBufferPool.h"

#include <stdexcept>

CircularBufferPool::CircularBufferPool(std::size_t pool_capacity, Buffer init_buffer)
    : _pool_capacity(pool_capacity),
      _pool_size(0),
      _write_index(0),
      _read_index(0),
      _pool(std::vector<Buffer>(pool_capacity, init_buffer))
{
}

void CircularBufferPool::pop_front()
{
    if (is_empty())
    {
        throw std::out_of_range("buffer is empty");
    }

    _read_index = (_read_index + 1) % _pool_capacity;
    --_pool_size;
}

void CircularBufferPool::move_next()
{
    if (is_full())
    {
        _read_index = (_read_index + 1) % _pool_capacity;
    }

    _write_index = (_write_index + 1) % _pool_capacity;
    _pool_size = std::min(_pool_size + 1, _pool_capacity);
}
