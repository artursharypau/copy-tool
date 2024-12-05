#include <array>
#include <cstddef>
#include <vector>

template <std::size_t ItemLength>
class CircularBuffer
{
public:
    explicit CircularBuffer(std::size_t capacity) : _capacity(capacity), _size(0), _writeIndex(0), _readIndex(0)
    {
        _buffer.resize(capacity);
    }

    void enqueue(std::array<char, ItemLength> item)
    {
        _buffer[_writeIndex] = item;
        _writeIndex = (_writeIndex + 1) % _capacity;

        if (_size < _capacity)
        {
            ++_size;
        }
        else
        {
            _readIndex = (_readIndex + 1) % _capacity;
        }
    }

    std::array<char, ItemLength> dequeue()
    {
        std::array<char, ItemLength> item = _buffer[_readIndex];
        _readIndex = (_readIndex + 1) % _capacity;

        --_size;

        return item;
    }

    bool is_empty()
    {
        return _size == 0;
    }

    bool is_full()
    {
        return _size == _capacity;
    }

private:
    std::size_t _capacity;
    std::size_t _size;
    std::size_t _writeIndex;
    std::size_t _readIndex;
    std::vector<std::array<char, ItemLength>> _buffer;
};
