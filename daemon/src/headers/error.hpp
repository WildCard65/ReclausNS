#ifndef __RECLAUSNS_ERROR_STATE_HPP__
#define __RECLAUSNS_ERROR_STATE_HPP__

#include <cstdlib>

namespace reclausns
{
    class error
    {
    private:
        static constexpr std::size_t max_length = 512u;

    public:
        enum class codes
        {
            none = 0,
        };

    public:
        void set_code(codes code, const char *format, ...) noexcept;
        codes get_code() const noexcept { return this->_code; }
        const char *get_message() const noexcept { return this->_message; }

    public:
        explicit operator bool() const noexcept { return this->_code != codes::none; }
        explicit operator int() const noexcept { return static_cast<int>(this->_code); }

    public:
        bool operator==(const error &other) const noexcept { return this->_code == other._code; }
        bool operator==(codes code) const noexcept { return this->_code == code; }
        bool operator!=(const error &other) const noexcept { return this->_code != other._code; }
        bool operator!=(codes code) const noexcept { return this->_code != code; }
        friend bool operator==(codes code, error &error) noexcept { return error._code == code; }
        friend bool operator!=(codes code, error &error) noexcept { return error._code != code; }

    private:
        codes _code;
        char _message[max_length];
    };
}

#endif /** __RECLAUSNS_ERROR_STATE_HPP__ */
