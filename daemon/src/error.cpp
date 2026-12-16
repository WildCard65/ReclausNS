#include <stdarg.h>
#include <stdio.h>

#include "error.hpp"

void reclausns::error::set_code(codes code, const char *format, ...) noexcept
{
    // Skip setting a message if we're doing 'no error occurred'.
    if (code == codes::none)
    {
        this->_message[0] = '\0';
        this->_code = codes::none;

        return;
    }

    va_list fmtArgs;
    va_start(fmtArgs, format);
    vsnprintf(this->_message, max_length, format, fmtArgs);
    va_end(fmtArgs);
    this->_code = code;
}
