#include "CopyService.h"

#include <fstream>
#include <iostream>
#include <thread>
#include <utility>
#include <vector>

CopyService::CopyService(std::size_t buffer_size, std::size_t buffer_item_size)
    : _buffer_item_size(buffer_item_size), _buffer(CircularBuffer(buffer_size)), _last_iteration_streamsize(0), _finished(false)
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

    while (!_finished)
    {
        std::vector<char> item(_buffer_item_size);
        file.read(&item[0], _buffer_item_size);

        {
            std::unique_lock<std::mutex> lock(_mtx);
            _cv.wait(lock, [this]
                     { return !_buffer.is_full(); });

            if (file.gcount() < _buffer_item_size)
            {
                _finished = true;
                _last_iteration_streamsize = file.gcount();
            }

            _buffer.push(std::move(item));
        }

        _cv.notify_one();
    }
}

void CopyService::write(const std::string& destination)
{
    std::ofstream file(destination, std::ios::binary);

    while (true)
    {
        std::vector<char> item;
        std::size_t streamsize_to_write;

        {
            std::unique_lock<std::mutex> lock(_mtx);
            _cv.wait(lock, [this]
                     { return !_buffer.is_empty() || _finished; });

            if (_finished && _buffer.is_empty())
            {
                break;
            }

            streamsize_to_write = get_streamsize_to_write();
            item = _buffer.pop();
        }

        _cv.notify_one();

        file.write(&item[0], streamsize_to_write);
    }
}

std::size_t CopyService::get_streamsize_to_write() const
{
    return _finished && _buffer.get_size() == 1 ? _last_iteration_streamsize : _buffer_item_size;
}
