#ifndef COPY_SERVICE_H
#define COPY_SERVICE_H

#include <atomic>
#include <condition_variable>
#include <mutex>
#include <string>

#include "../utils/Buffer.h"
#include "../utils/CircularBufferPool.h"

class CopyService
{
public:
    CopyService(std::size_t pool_capacity, Buffer init_buffer);

    void copy(const std::string& source, const std::string& destination);

private:
    CircularBufferPool _buffer_pool;

    std::atomic_bool _finished;
    std::mutex _mtx;
    std::condition_variable _cv;

    void read(const std::string& source);
    void write(const std::string& destination);

    inline void wait_for_capacity();
    inline void wait_for_filling();
};

#endif
