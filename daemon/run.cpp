#include <new>
#include <stdio.h>

#include "error.hpp"
#include "daemon.hpp"

reclausns::daemon ns_daemon{};

#ifdef _WIN32
int wmain(int argc, wchar_t *argv[]) noexcept
{
    return 0;
}
#else
int main(int argc, char* argv[]) noexcept
{
    return 0;
}
#endif
