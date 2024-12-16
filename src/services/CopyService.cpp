#include "CopyService.h"

#include <fstream>
#include <thread>

CopyService::CopyService(std::size_t pool_capacity, std::size_t buffer_capacity)
    : _circular_buffer(CircularBuffer(pool_capacity, buffer_capacity)), _finished(false)
{
}

void CopyService::copy(const std::string& source, const std::string& destination)
{
    std::thread reader(&CopyService::read, this, std::cref(source));
    std::thread writer(&CopyService::write, this, std::cref(destination));

    reader.join();
    writer.join();
}

void CopyService::read(const std::string& source)
{
    std::ifstream file(source, std::ios::binary);

    while (true)
    {
        {
            // wait if buffer is full
            std::unique_lock<std::mutex> lock(_mtx);
            _cv.wait(lock, [this]
                     { return !_circular_buffer.is_full(); });
        }

        // get and apply changes
        CircularBuffer::buffer_t& buffer = _circular_buffer.back();
        file.read(buffer.second.data(), _circular_buffer.get_buffer_capacity());
        buffer.first = file.gcount();

        if (buffer.first == 0)
        {
            break;
        }

        {
            // commit changes
            std::unique_lock<std::mutex> lock(_mtx);
            _circular_buffer.commit();
        }

        _cv.notify_one();
    }

    {
        std::unique_lock<std::mutex> lock(_mtx);
        _finished = true;
    }

    _cv.notify_one();
}

void CopyService::write(const std::string& destination)
{
    std::ofstream file(destination, std::ios::binary);

    while (true)
    {
        {
            std::unique_lock<std::mutex> lock(_mtx);
            _cv.wait(lock, [this]
                     { return !_circular_buffer.is_empty() || _finished; });
        }

        CircularBuffer::buffer_t& buffer = _circular_buffer.front();
        file.write(buffer.second.data(), buffer.first);

        {
            std::unique_lock<std::mutex> lock(_mtx);
            _circular_buffer.pop_front();

            if (_finished && _circular_buffer.is_empty())
            {
                break;
            }
        }

        _cv.notify_one();
    }
}
