#include "CopyService.h"

#include <cstddef>
#include <fstream>
#include <iostream>
#include <thread>
#include <utility>
#include <vector>

CopyService::CopyService(std::size_t buffer_size, std::size_t buffer_item_size)
    : _buffer_item_size(buffer_item_size), _buffer(CircularBuffer(buffer_size)), _finished(false)
{
}

void CopyService::copy(const std::string& source, const std::string& destination)
{
    if (true)
    {
        std::thread reader(&CopyService::read, this, std::cref(source));
        std::thread writer(&CopyService::write, this, std::cref(destination));

        reader.join();
        writer.join();
    }
}

void CopyService::read(const std::string& source)
{
    std::ifstream file(source, std::ios::binary);

    while (true)
    {
        std::vector<char> item(_buffer_item_size);
        file.read(&item[0], _buffer_item_size);

        if (file.gcount() == 0)
        {
            break;
        }

        {
            std::unique_lock<std::mutex> lock(_mtx);
            _cv.wait(lock, [this]
                     { return !_buffer.is_full(); });

            _buffer.push(std::move(item));
        }

        _cv.notify_one();
    }

    std::unique_lock<std::mutex> lock(_mtx);
    _finished = true;
    _cv.notify_one();
}

void CopyService::write(const std::string& destination)
{
    std::ofstream file(destination, std::ios::binary);

    while (true)
    {
        std::vector<char> item;

        {
            std::unique_lock<std::mutex> lock(_mtx);
            _cv.wait(lock, [this]
                     { return !_buffer.is_empty() || _finished; });

            if (_finished && _buffer.is_empty())
            {
                break;
            }

            item = _buffer.pop();
        }

        _cv.notify_one();

        file.write(&item[0], item.size());
    }
}

// TODO: move to another place
bool CopyService::rewrite(const std::string& destination)
{
    bool result;
    std::ifstream file(destination, std::ios::binary);

    if (file.peek() == std::ifstream::traits_type::eof())
    {
        result = true;
    }
    else
    {
        std::cout << "there is already data in the file: "
                  << destination << ", do you want to rewrite it? [Y/N]"
                  << '\n'
                  << "> ";

        char ch;
        std::cin >> ch;
        switch (ch)
        {
        case 'y':
        case 'Y':
            result = true;
            break;

        case 'n':
        case 'N':
            result = false;
            break;

        default:
            std::cout << '\n'
                      << "invalid character, the data won't be rewritten";
            result = false;
            break;
        }
    }

    return result;
}
