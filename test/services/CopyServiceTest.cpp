#include <gtest/gtest.h>

#include <filesystem>
#include <fstream>
#include <istream>
#include <sstream>
#include <string>

#include "../../src/services/CopyService.h"
#include "DelayedBuffer.h"

std::string _input;
std::string _output;

void init(const int count);
std::string generate_input_string(const int count);

TEST(CopyServiceTest, DataIsCopiedFromFile)
{
    const int count = 4096 * 4096;
    const std::string src_path = "_input";
    const std::string dest_path = "_output";
    init(count);

    // arrange an input file
    std::ofstream writer(src_path, std::ios::binary);
    writer.write(_input.data(), count);
    writer.flush();
    writer.close();

    // arrange source and destination
    std::ifstream source(src_path, std::ios::binary);
    std::ofstream destination(dest_path, std::ios::binary);

    // do a copy
    CopyService service(4, 32);
    service.copy(source, destination);

    // close source and destination
    source.close();
    destination.close();

    // read the copied data
    std::ifstream reader(dest_path, std::ios::binary);
    reader.read(_output.data(), count);
    reader.close();

    // assert
    EXPECT_TRUE(std::filesystem::exists(dest_path));
    EXPECT_FALSE(std::filesystem::is_empty(dest_path));
    EXPECT_EQ(_input.length(), _output.length());
    EXPECT_TRUE(_input == _output);
}

TEST(CopyServiceTest, DataIsCopiedFromMemory)
{
    init(4096 * 4096);

    // arrange source and destination
    std::stringstream source(_input);
    std::stringstream destination;

    // do a copy
    CopyService service(4, 32);
    service.copy(source, destination);

    // read the copied data
    _output = destination.str();

    // assert
    EXPECT_EQ(_input.length(), _output.length());
    EXPECT_TRUE(_input == _output);
}

TEST(CopyServiceTest, DataIsCopiedUsingDelayedRead)
{
    const int count = 1024;
    init(count);

    // arrange source and destination
    DelayedBuffer delayed_buffer;
    std::iostream source(&delayed_buffer);
    source.write(_input.c_str(), count);
    std::stringstream destination;

    // do a copy
    CopyService service(4, 8);
    service.copy(source, destination);

    // read the copied data
    _output = destination.str();

    // assert
    EXPECT_EQ(_input.length(), _output.length());
    EXPECT_TRUE(_input == _output);
}

TEST(CopyServiceTest, DataIsCopiedUsingDelayedWrite)
{
    const int count = 1024;
    init(count);

    // arrange source and destination
    std::stringstream source(_input);
    DelayedBuffer delayed_buffer;
    std::iostream destination(&delayed_buffer);

    // do a copy
    CopyService service(4, 8);
    service.copy(source, destination);

    // read the copied data
    destination.read(_output.data(), count);

    // assert
    EXPECT_EQ(_input.length(), _output.length());
    EXPECT_TRUE(_input == _output);
}

void init(const int count)
{
    std::string _input = generate_input_string(count);

    std::string _output;
    _output.resize(count);
}

std::string generate_input_string(const int count)
{
    static const char symbols[] =
        "0123456789"
        "ABCDEFGHIJKLMNOPQRSTUVWXYZ"
        "abcdefghijklmnopqrstuvwxyz"
        "\n \t"
        "<>?/:;'|[]{}`~!@#$%^&*()_+=-";

    std::string temp_s;
    temp_s.reserve(count);

    for (int i = 0; i < count; ++i)
    {
        temp_s += symbols[std::rand() % (sizeof(symbols) - 1)];
    }

    return temp_s;
}
