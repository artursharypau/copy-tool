#include <gtest/gtest.h>

#include <vector>

#include "../../src/utils/CircularBufferPool.h"

// TEST(CircularBufferTest, CommonCase)
// {
//     int count = 100;
//     CircularBuffer buffer(count);

//     for (int i = 1; i <= count; ++i)
//     {
//         buffer.push(std::make_pair(i, std::vector<char>(i, i)));
//     }

//     EXPECT_TRUE(buffer.is_full());

//     for (int i = 1; i <= count; ++i)
//     {
//         std::pair<std::streamsize, std::vector<char>> expected = std::make_pair(i, std::vector<char>(i, i));
//         std::pair<std::streamsize, std::vector<char>> actual = buffer.pop();

//         EXPECT_EQ(expected.first, actual.first);
//         EXPECT_EQ(expected.second, actual.second);
//     }

//     EXPECT_TRUE(buffer.is_empty());
// }

// TEST(CircularBufferTest, OverflowCase)
// {
//     CircularBuffer buffer(3);

//     std::pair<std::streamsize, std::vector<char>> item1 = std::make_pair(1, std::vector<char>(1, 1));
//     std::pair<std::streamsize, std::vector<char>> item2 = std::make_pair(2, std::vector<char>(2, 2));
//     std::pair<std::streamsize, std::vector<char>> item3 = std::make_pair(3, std::vector<char>(3, 3));
//     std::pair<std::streamsize, std::vector<char>> item4 = std::make_pair(4, std::vector<char>(4, 4));
//     std::pair<std::streamsize, std::vector<char>> item5 = std::make_pair(5, std::vector<char>(5, 5));

//     buffer.push(item1);
//     buffer.push(item2);
//     buffer.push(item3);

//     EXPECT_TRUE(buffer.is_full());

//     // rewrite the first and the second items
//     buffer.push(item4);
//     buffer.push(item5);

//     std::pair<std::streamsize, std::vector<char>> actual1 = buffer.pop();
//     EXPECT_EQ(item3.first, actual1.first);
//     EXPECT_EQ(item3.second, actual1.second);

//     std::pair<std::streamsize, std::vector<char>> actual2 = buffer.pop();
//     EXPECT_EQ(item4.first, actual2.first);
//     EXPECT_EQ(item4.second, actual2.second);

//     std::pair<std::streamsize, std::vector<char>> actual3 = buffer.pop();
//     EXPECT_EQ(item5.first, actual3.first);
//     EXPECT_EQ(item5.second, actual3.second);

//     EXPECT_TRUE(buffer.is_empty());
// }
