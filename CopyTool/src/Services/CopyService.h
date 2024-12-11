#ifndef COPY_SERVICE_H
#define COPY_SERVICE_H

#include <condition_variable>
#include <mutex>
#include <string>

#include "../utils/CircularBuffer.h"

class CopyService
{
public:
    CopyService(std::size_t buffer_size, std::size_t buffer_item_size);
    CopyService(const CopyService&) = delete;
    CopyService(CopyService&&) = delete;

    CopyService& operator=(const CopyService&) = delete;
    CopyService& operator=(CopyService&&) = delete;

    void copy(const std::string& source, const std::string& destination);

private:
    const std::size_t _buffer_item_size;
    CircularBuffer _buffer;

    bool _finished;
    std::mutex _mtx;
    std::condition_variable _cv;

    void read(const std::string& source);
    void write(const std::string& destination);
};

#endif
