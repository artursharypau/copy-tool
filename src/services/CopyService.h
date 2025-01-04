#ifndef COPY_SERVICE_H
#define COPY_SERVICE_H

#include <condition_variable>
#include <mutex>
#include <string>

#include "../utils/CircularBufferPool.h"

class CopyService
{
public:
    CopyService(std::size_t pool_capacity, std::size_t buffer_capacity);

    void copy(const std::string& source, const std::string& destination);

private:
    void produce(const std::string& source);
    void consume(const std::string& destination);

    void wait_for_capacity();
    void wait_for_filling();

    CircularBufferPool _buffer_pool;
    std::mutex _mtx;
    std::condition_variable _cv;
    bool _finished;
};

#endif
