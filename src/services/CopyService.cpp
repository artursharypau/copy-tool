#include "CopyService.h"

#include <fstream>
#include <thread>

CopyService::CopyService(std::size_t pool_capacity, std::size_t buffer_capacity)
    : _buffer_pool(CircularBufferPool(pool_capacity, buffer_capacity)), _finished(false)
{
}

void CopyService::copy(const std::string& source, const std::string& destination)
{
    std::thread producer(&CopyService::produce, this, std::cref(source));
    std::thread consumer(&CopyService::consume, this, std::cref(destination));

    producer.join();
    consumer.join();
}

void CopyService::produce(const std::string& source)
{
    std::ifstream file(source, std::ios::binary);

    while (true)
    {
        wait_for_capacity();

        Buffer& buffer = _buffer_pool.acquire_for_produce();
        file.read(buffer.content.data(), buffer.capacity);
        buffer.size = file.gcount();

        if (buffer.size == 0)
        {
            break;
        }

        {
            std::unique_lock<std::mutex> lock(_mtx);
            _buffer_pool.release_after_produce();
        }

        _cv.notify_one();
    }

    {
        std::unique_lock<std::mutex> lock(_mtx);
        _finished = true;
    }
    _cv.notify_one();
}

void CopyService::consume(const std::string& destination)
{
    std::ofstream file(destination, std::ios::binary);

    while (true)
    {
        wait_for_filling();

        {
            std::unique_lock<std::mutex> lock(_mtx);
            if (_finished && _buffer_pool.is_empty())
            {
                break;
            }
        }

        Buffer& buffer = _buffer_pool.acquire_for_consume();
        file.write(buffer.content.data(), buffer.size);

        {
            std::unique_lock<std::mutex> lock(_mtx);
            _buffer_pool.release_after_consume();
        }

        _cv.notify_one();
    }
}

void CopyService::wait_for_capacity()
{
    std::unique_lock<std::mutex> lock(_mtx);
    _cv.wait(lock, [this]
             { return !_buffer_pool.is_full(); });
}

void CopyService::wait_for_filling()
{
    std::unique_lock<std::mutex> lock(_mtx);
    _cv.wait(lock, [this]
             { return !_buffer_pool.is_empty() || _finished; });
}
