#include "daemon.hpp"

reclausns::daemon ns_daemon{};

int exec_daemon(int argc, char **argv) noexcept
{
    reclausns::error result{};
    ns_daemon.run(result);

    return static_cast<int>(result);
}

#ifdef _WIN32
int wmain(int argc, wchar_t *argv[]) noexcept
{
    return 0;
}
#else
int main(int argc, char* argv[]) noexcept
{
    return exec_daemon(argc, argv);
}
#endif
