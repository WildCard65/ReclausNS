#include <stdio.h>

#ifdef _WIN32
#  include "unicode.hpp"
#endif

#include "cxx_alloc.hpp"
#include "error.hpp"
#include "daemon.hpp"

static reclausns::daemon nsdaemon;

static void exec_daemon(int argc, char **argv, reclausns::error &error)
{
    nsdaemon.load_config(argc, argv, error);
    if (error)
        return;

    nsdaemon.run(error);
}

#ifdef _WIN32
int wmain(int argc, wchar_t **argv)
{
    reclausns::error error{};
    char **new_argv = new char*[argc + 1]{nullptr};
    if (!new_argv)
    {
        error.set_code(reclausns::error::codes::bad_memory_allocation, "Unable to allocate %zu bytes of memory", (static_cast<size_t>(argc + 1) * sizeof(char*)));
        goto wmain_exit;
    }

    if (argc > 0)
    {
        for (int i = 0; i < argc; ++i)
        {
            new_argv[i] = nullptr;
            auto result = from_utf16_to_utf8(argv[i], error);
            if (!result)
                goto wmain_exit;
            new_argv[i] = result;
        }
    }

    exec_daemon(argc, new_argv, error);
wmain_exit:
    if (new_argv)
    {
        for (int i = 0; i < argc; ++i)
        {
            if (!new_argv[i])
                break;
            delete[] new_argv[i];
        }
        delete[] new_argv;
    }
#else
int main(int argc, char* argv[])
{
    reclausns::error error{};
    exec_daemon(argc, argv, error);
#endif
    if (error)
        fprintf(stderr, "%s\n", error.get_message());
    return static_cast<int>(error);
}
