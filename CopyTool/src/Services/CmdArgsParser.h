#include <string>

class CmdArgsParser
{
public:
    CmdArgsParser(int argc, char* argv[]);

    const std::string& get_source() const;
    const std::string& get_destination() const;

private:
    constexpr static const char delimiter = '=';
    constexpr static const char* source_tokens[] = {"source=", "src=", "s="};
    constexpr static const char* destination_tokens[] = {"destination=", "dest=", "d="};

    std::string src;
    std::string dest;

    void parse(const std::string_view& arg);
    void map(const std::string_view& arg, std::string& target, const std::string_view& token);
};
