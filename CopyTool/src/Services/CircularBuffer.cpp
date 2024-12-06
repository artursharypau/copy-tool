#include "CircularBuffer.h"

#include <stdexcept>
#include <vector>

CircularBuffer::CircularBuffer(std::size_t capacity)
    : _capacity(capacity),
      _size(0),
      _writeIndex(0),
      _readIndex(0),
      _buffer(std::vector<std::vector<char>>(capacity))
{
}

bool CircularBuffer::is_empty() const
{
    return _size == 0;
}

bool CircularBuffer::is_full() const
{
    return _size == _capacity;
}

void CircularBuffer::push(std::vector<char> item)
{
    {
        if (is_full())
        {
            _readIndex = (_readIndex + 1) % _capacity;
        }
        else
        {
            ++_size;
        }

        _buffer[_writeIndex] = item;
        _writeIndex = (_writeIndex + 1) % _capacity;
    }
}

std::vector<char> CircularBuffer::pop()
{
    if (is_empty())
    {
        throw std::out_of_range("buffer is empty");
    }

    std::vector<char> item = _buffer[_readIndex];
    _readIndex = (_readIndex + 1) % _capacity;
    --_size;

    return item;
}
