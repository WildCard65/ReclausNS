#ifndef __RECLAUSNS_DAEMON_HPP__
#define __RECLAUSNS_DAEMON_HPP__

#include "error.hpp"

namespace reclausns
{
    class daemon
    {
    public:
        constexpr daemon() noexcept {}

    public:
        void run(error &error) noexcept;
        void load_config(int argc, char **argv, error &error) noexcept;
    };
}

#endif /** __RECLAUSNS_DAEMON_HPP__ */
