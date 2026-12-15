#ifndef __RECLAUSNS_ERROR_STATE_HPP__
#define __RECLAUSNS_ERROR_STATE_HPP__

#include <stdlib.h>

namespace reclausns
{
    enum class error_code
    {
        none = 0
    };

    class runtime_error
    {
    private:
        static constexpr size_t messageLength = 512u;

    public:
        constexpr runtime_error() noexcept : _code{error_code::none}, _message{'\0'} {}
        ~runtime_error() noexcept = default;

    public:
        void set(error_code code, const char *format, ...) noexcept;

    public:
        error_code get_code() const noexcept { return _code; }
        const char *get_message() const noexcept { return _message; }

    private:
        error_code _code;
        char _message[messageLength];
    };
}

#endif /** __RECLAUSNS_ERROR_STATE_HPP__ */
