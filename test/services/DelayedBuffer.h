#include <chrono>
#include <streambuf>
#include <string>
#include <thread>

class DelayedBuffer : public std::streambuf
{
protected:
    int_type uflow() override
    {
        std::this_thread::sleep_for(std::chrono::milliseconds(100));

        if (_position >= _data.size())
        {
            return traits_type::eof();
        }

        return traits_type::to_int_type(_data[_position++]);
    }

    int_type overflow(int_type ch) override
    {
        std::this_thread::sleep_for(std::chrono::milliseconds(100));

        if (ch != traits_type::eof())
        {
            _data += static_cast<char>(ch);

            return ch;
        }

        return traits_type::eof();
    }

private:
    std::string _data;
    size_t _position = 0;
};