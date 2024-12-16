#ifndef CIRCULAR_BUFFER_H
#define CIRCULAR_BUFFER_H

#include <cstddef>
#include <ios>
#include <vector>

class CircularBuffer
{
public:
    typedef std::pair<std::streamsize, std::vector<char>> buffer_t;

    CircularBuffer(std::size_t pool_capacity, std::size_t buffer_capacity);

    void pop_front();
    void commit();

    buffer_t& front()
    {
        return _pool[_read_index];
    }

    buffer_t& back()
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

    std::size_t get_buffer_capacity() const
    {
        return _buffer_capacity;
    }

private:
    std::size_t _pool_capacity;
    std::size_t _pool_size;
    std::size_t _buffer_capacity;
    std::size_t _write_index;
    std::size_t _read_index;
    std::vector<buffer_t> _pool;
};

#endif
