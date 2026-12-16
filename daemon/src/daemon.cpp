#include "daemon.hpp"

void reclausns::daemon::run(error &error) noexcept
{
}

void reclausns::daemon::load_config(int argc, char **argv, error &error) noexcept
{
    error.set_code(error::codes::bad_config, "TODO: Implement loading configuration code");
}
