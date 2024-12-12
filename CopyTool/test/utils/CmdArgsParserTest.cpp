#include <gtest/gtest.h>

#include <string>

#include "../../src/utils/CmdArgsParser.h"
#include "gtest/gtest.h"

TEST(CmdArgsParserTest, EmptyArgs)
{
    CmdArgsParser parser(0, nullptr);

    EXPECT_EQ(parser.get_source(), "");
    EXPECT_EQ(parser.get_destination(), "");
}

TEST(CmdArgsParserTest, SourceIsMapped)
{
    std::string first_arg = "myapppath";

    char* val1[2];
    val1[0] = first_arg.data();
    val1[1] = const_cast<char*>("source=input");

    char* val2[2];
    val2[0] = first_arg.data();
    val2[1] = const_cast<char*>("src=input");

    char* val3[2];
    val3[0] = first_arg.data();
    val3[1] = const_cast<char*>("s=input");

    for (char** val : {val1, val2, val3})
    {
        CmdArgsParser parser(2, val);

        EXPECT_EQ(parser.get_source(), "input");
    }
}

TEST(CmdArgsParserTest, DestinationIsMapped)
{
    std::string first_arg = "myapppath";

    char* val1[2];
    val1[0] = first_arg.data();
    val1[1] = const_cast<char*>("destination=../../../files/output");

    char* val2[2];
    val2[0] = first_arg.data();
    val2[1] = const_cast<char*>("dest=../../../files/output");

    char* val3[2];
    val3[0] = first_arg.data();
    val3[1] = const_cast<char*>("d=../../../files/output");

    for (char** val : {val1, val2, val3})
    {
        CmdArgsParser parser(2, val);

        EXPECT_EQ(parser.get_destination(), "../../../files/output");
    }
}
