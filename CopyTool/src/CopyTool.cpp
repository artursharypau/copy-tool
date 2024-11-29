#include <iostream>

#include "CopyService.h"

int main(int argc, char* argv[])
{
    if (argc < 3)
    {
        std::cerr << "invalid args count";

        return 1;
    }

    CopyService copy_service;
    copy_service.copy(argv[1], argv[2]);

    return 0;
}
