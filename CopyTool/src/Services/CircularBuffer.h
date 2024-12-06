#include <cstddef>
#include <vector>

class CircularBuffer
{
public:
    explicit CircularBuffer(std::size_t capacity);

    bool is_empty() const;
    bool is_full() const;
    void push(std::vector<char> item);
    std::vector<char> pop();

private:
    std::size_t _capacity;
    std::size_t _size;
    std::size_t _writeIndex;
    std::size_t _readIndex;
    std::vector<std::vector<char>> _buffer;
};
