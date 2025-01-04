// #include <gtest/gtest.h>

// #include <filesystem>
// #include <fstream>
// #include <string>

// #include "../../src/services/CopyService.h"

// std::string generate_input_string(const int count);

// TEST(CopyServiceTest, FileIsCopied)
// {
//     const int count = 1048576;
//     const std::string src_path = "input";
//     const std::string dest_path = "output";

//     std::string input = generate_input_string(count);
//     std::string output;
//     output.resize(count);

//     // create an input file
//     std::ofstream writer(src_path, std::ios::binary);
//     writer.write(input.data(), count);
//     writer.flush();

//     // do a copy
//     CopyService service(5, 15);
//     service.copy(src_path, dest_path);

//     // read the output file
//     std::ifstream reader(dest_path, std::ios::binary);
//     reader.read(output.data(), count);

//     EXPECT_TRUE(std::filesystem::exists(dest_path));
//     EXPECT_FALSE(std::filesystem::is_empty(dest_path));
//     EXPECT_EQ(input.length(), output.length());
//     EXPECT_TRUE(input == output);
// }

// std::string generate_input_string(const int count)
// {
//     static const char symbols[] =
//         "0123456789"
//         "ABCDEFGHIJKLMNOPQRSTUVWXYZ"
//         "abcdefghijklmnopqrstuvwxyz"
//         "\n \t"
//         "<>?/:;'|[]{}`~!@#$%^&*()_+=-";

//     std::string temp_s;
//     temp_s.reserve(count);

//     for (int i = 0; i < count; ++i)
//     {
//         temp_s += symbols[std::rand() % (sizeof(symbols) - 1)];
//     }

//     return temp_s;
// }
