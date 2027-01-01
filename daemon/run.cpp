#include <new>

#include "error.hpp"
#include "daemon.hpp"

reclausns::daemon ns_daemon{};

int exec_daemon(int argc, char **argv) noexcept
{
    reclausns::error result{};
    ns_daemon.run(result);

    auto ptr = ::operator new(46, static_cast<std::align_val_t>(1u << 10), std::nothrow);
    ::operator delete(ptr, std::nothrow);
    ::operator delete(nullptr, std::nothrow);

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
