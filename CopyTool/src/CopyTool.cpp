#include <filesystem>
#include <iostream>

#include "Services/CmdArgsParser.h"
#include "Services/CopyService.h"

bool rewrite(const std::string& destination);

int main(int argc, char* argv[])
{
    if (argc < 3)
    {
        std::cerr << "invalid args count";

        return 1;
    }

    CmdArgsParser parser(argc, argv);

    if (!std::filesystem::exists(parser.get_source()))
    {
        std::cerr << "file " << parser.get_source() << " does not exist";

        return 1;
    }

    if (rewrite(parser.get_destination()))
    {
        CopyService copy_service(100, 1048576);
        copy_service.copy(parser.get_source(), parser.get_destination());
    }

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
