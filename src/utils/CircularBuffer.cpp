#include "CircularBuffer.h"

CircularBuffer::CircularBuffer(std::size_t pool_capacity, std::size_t buffer_capacity)
    : _pool_capacity(pool_capacity),
      _pool_size(0),
      _buffer_capacity(buffer_capacity),
      _write_index(0),
      _read_index(0),
      _pool(std::vector<buffer_t>(pool_capacity, std::make_pair(0, std::vector<char>(_buffer_capacity))))
{
}

void CircularBuffer::pop_front()
{
    if (is_empty())
    {
        throw std::out_of_range("buffer is empty");
    }

    _read_index = (_read_index + 1) % _pool_capacity;
    --_pool_size;
}

void CircularBuffer::commit()
{
    if (is_full())
    {
        _read_index = (_read_index + 1) % _pool_capacity;
    }
    else
    {
        ++_pool_size;
    }

    _write_index = (_write_index + 1) % _pool_capacity;
}
