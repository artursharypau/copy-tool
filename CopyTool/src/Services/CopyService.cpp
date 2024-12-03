#include "CopyService.h"

#include <fstream>
#include <iostream>
#include <thread>

CopyService::CopyService()
    : buffer_size(4096), buffer(std::make_unique<char[]>(4096)), chars_to_write(0), ready(false)
{
}

CopyService::CopyService(size_t bf_size)
    : buffer_size(bf_size), buffer(std::make_unique<char[]>(bf_size)), chars_to_write(0), ready(false)
{
}

void CopyService::copy(const std::string& source, const std::string& destination)
{
    if (rewrite(destination))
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
        std::unique_lock<std::mutex> lock(mtx);
        cv.wait(lock, [this]
                { return !ready; });

        file.read(buffer.get(), buffer_size);
        chars_to_write = file.gcount();

        ready = true;
        cv.notify_one();

        if (chars_to_write == 0)
        {
            break;
        }
    }
}

void CopyService::write(const std::string& destination)
{
    std::ofstream file(destination, std::ios::binary);

    while (true)
    {
        std::unique_lock<std::mutex> lock(mtx);
        cv.wait(lock, [this]
                { return ready; });

        file.write(buffer.get(), chars_to_write);

        ready = false;
        cv.notify_one();

        if (chars_to_write == 0)
        {
            break;
        }
    }
}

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
