#include "CmdArgsParser.h"

#include <string>
#include <string_view>

CmdArgsParser::CmdArgsParser(int argc, char* argv[])
{
    for (size_t i = 1; i < argc; i++)
    {
        parse(argv[i]);
    }
}

const std::string& CmdArgsParser::get_source() const
{
    return src;
}

const std::string& CmdArgsParser::get_destination() const
{
    return dest;
}

void CmdArgsParser::parse(const std::string_view& arg)
{
    if (src.empty())
    {
        for (size_t j = 0; j < sizeof(source_tokens) / sizeof(source_tokens[0]); j++)
        {
            map(arg, src, source_tokens[j]);

            if (!src.empty())
            {
                return;
            }
        }
    }

    if (dest.empty())
    {
        for (size_t j = 0; j < sizeof(destination_tokens) / sizeof(destination_tokens[0]); j++)
        {
            map(arg, dest, destination_tokens[j]);

            if (!src.empty())
            {
                return;
            }
        }
    }
}

void CmdArgsParser::map(const std::string_view& arg, std::string& target, const std::string_view& token)
{
    if (arg.find(token) != std::string::npos)
    {
        const std::size_t delimiter_pos = arg.find(delimiter);
        target = arg.substr(delimiter_pos + 1);
    }
}
