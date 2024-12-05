#pragma once

#include <condition_variable>
#include <cstddef>
#include <mutex>
#include <string>

#include "CircularBuffer.cpp"

class CopyService
{
public:
    explicit CopyService(size_t buffer_size);
    CopyService(const CopyService&) = delete;
    CopyService(CopyService&&) = delete;

    CopyService& operator=(const CopyService&) = delete;
    CopyService& operator=(CopyService&&) = delete;

    void copy(const std::string& source, const std::string& destination);

private:
    constexpr static const std::size_t BufferItemLength = 3;

    std::size_t _buffer_size;
    CircularBuffer<BufferItemLength> _buffer;

    bool _finished;
    std::mutex _mtx;
    std::condition_variable _cv;

    void read(const std::string& source);
    void write(const std::string& destination);
    bool rewrite(const std::string& destination);
};
