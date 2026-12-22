#include "HotelSystem.h"
#include <iostream>
#include <cstring>

#ifdef _WIN32
#include <direct.h>
#endif

int main(int argc, char* argv[]) {
#ifdef _WIN32
    if (argc > 0 && argv[0] && argv[0][0]) {
        char executablePath[1024];
        std::strncpy(executablePath, argv[0], sizeof(executablePath) - 1);
        executablePath[sizeof(executablePath) - 1] = '\0';
        char* separator = strrchr(executablePath, '\\');
        if (!separator) separator = strrchr(executablePath, '/');
        if (separator) {
            *separator = '\0';
            if (_chdir(executablePath) != 0) {
                std::cout << "LOI: Khong the chuyen thu muc lam viec sang "
                          << executablePath << "\n";
            }
        }
    }
#endif

    HotelSystem system;
    system.run();
    return 0;
}
