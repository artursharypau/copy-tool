#include <iostream>

#include "Services/CmdArgsParser.h"
#include "Services/CopyService.h"

int main(int argc, char* argv[])
{
    if (argc < 3)
    {
        std::cerr << "invalid args count";

        return 1;
    }

    CmdArgsParser parser(argc, argv);
    CopyService copy_service(10, 15);
    copy_service.copy(parser.get_source(), parser.get_destination());

    return 0;
}
