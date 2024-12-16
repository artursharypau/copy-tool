#include <filesystem>
#include <iostream>

#include "models/Buffer.h"
#include "services/CopyService.h"
#include "utils/CmdArgsParser.h"

bool rewrite(const std::string& destination);

void do_work(CmdArgsParser& parser)
{
    CopyService copy_service(100, Buffer(1048576));
    copy_service.copy(parser.get_source(), parser.get_destination());
}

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

    std::chrono::time_point start = std::chrono::high_resolution_clock::now();

    for (int i = 0; i < 30; ++i)
    {
        do_work(parser);
    }

    std::chrono::time_point end = std::chrono::high_resolution_clock::now();
    auto duration = std::chrono::duration_cast<std::chrono::milliseconds>(end - start);

    std::cout << "duration: " << duration.count() / 30 << '\n';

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
