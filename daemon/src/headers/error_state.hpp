#ifndef __RECLAUSNS_ERROR_STATE_HPP__
#define __RECLAUSNS_ERROR_STATE_HPP__

#include <stdlib.h>

namespace reclausns::error
{
    enum class code
    {
        none = 0
    };

    class state
    {
    private:
        static constexpr size_t messageLength = 512u;

    public:
        constexpr state() noexcept : _code{code::none}, _message{'\0'} {}
        ~state() noexcept = default;

    public:
        void set(code code, const char *format, ...) noexcept;

    public:
        code get_code() const noexcept { return _code; }
        const char *get_message() const noexcept { return _message; }

    private:
        code _code;
        char _message[messageLength];
    };
}

#endif /** __RECLAUSNS_ERROR_STATE_HPP__ */
