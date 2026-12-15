#include "daemon.hpp"

int reclausns::daemon::run() noexcept
{
    return static_cast<int>(this->_error.get_code());
}