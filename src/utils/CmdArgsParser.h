#ifndef CMD_ARG_PARSER_H
#define CMD_ARG_PARSER_H

#include <array>
#include <string>

class CmdArgsParser
{
public:
    CmdArgsParser(int argc, char* argv[]);

    const std::string& get_source() const;
    const std::string& get_destination() const;

private:
    constexpr static const char delimiter = '=';

    const std::array<std::string, 3> source_tokens = {"source=", "src=", "s="};
    const std::array<std::string, 3> destination_tokens = {"destination=", "dest=", "d="};

    std::string source;
    std::string destination;

    template <std::size_t Size>
    std::string get(const std::string_view arg, const std::array<std::string, Size> tokens) const
    {
        std::string output;

        for (size_t i = 0; i < tokens.size(); i++)
        {
            if (arg.find(tokens[i]) != std::string::npos)
            {
                const std::size_t delimiter_pos = arg.find(delimiter);

                output = arg.substr(delimiter_pos + 1);

                break;
            }
        }

        return output;
    }
};

#endif
