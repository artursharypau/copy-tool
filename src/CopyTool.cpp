#include <filesystem>
#include <fstream>
#include <iostream>

#include "services/CopyService.h"
#include "utils/CmdArgsParser.h"

bool rewrite(const std::string& destination);

int main(int argc, char* argv[])
{
    if (argc < 3)
    {
        std::cout << "invalid args count";

        return 0;
    }

    CmdArgsParser parser(argc, argv);

    if (!std::filesystem::exists(parser.get_source()))
    {
        std::cout << "file " << parser.get_source() << " does not exist";

        return 0;
    }

    std::ifstream source(parser.get_source(), std::ios::binary);
    std::ofstream destination(parser.get_destination(), std::ios::binary);

    CopyService copy_service(32, 1024 * 1024);
    copy_service.copy(source, destination);

    return 0;
}

bool rewrite(const std::string& destination)
{
    bool result;

    if (std::filesystem::exists(destination) && !std::filesystem::is_empty(destination))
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
            std::cout << "invalid character, the data won't be rewritten" << '\n';
            result = false;
            break;
        }
    }
    else
    {
        result = true;
    }

    return result;
}
