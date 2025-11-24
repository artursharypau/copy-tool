#ifndef COPY_SERVICE_H
#define COPY_SERVICE_H

#include <condition_variable>
#include <istream>
#include <mutex>
#include <ostream>

#include "../utils/BufferPool.h"

class CopyService
{
public:
    CopyService(std::size_t pool_capacity, std::size_t buffer_capacity);

    void copy(std::basic_istream<char>& source, std::basic_ostream<char>& destination);

private:
    void produce(std::basic_istream<char>& source);
    void consume(std::basic_ostream<char>& destination);

    void wait_for_capacity(std::unique_lock<std::mutex>& lock);
    void wait_for_filling(std::unique_lock<std::mutex>& lock);

    BufferPool _buffer_pool;
    std::mutex _mtx;
    std::condition_variable _cv;
    bool _finished;
};

#endif
