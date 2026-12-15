#ifndef __RECLAUSNS_DAEMON_HPP__
#define __RECLAUSNS_DAEMON_HPP__

#include "error_state.hpp"

namespace reclausns
{
    class daemon
    {
    public:
        constexpr daemon() noexcept : _error() {}

    public:
        int run() noexcept;

    private:
        error::state _error;
    };
}

#endif /** __RECLAUSNS_DAEMON_HPP__ */
