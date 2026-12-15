#include "error_state.hpp"

#include <stdarg.h>
#include <stdio.h>

void reclausns::error::state::set(code code, const char *format, ...) noexcept
{
    va_list fmtArgs;
    va_start(fmtArgs, format);
    vsnprintf(this->_message, state::messageLength, format, fmtArgs);
    va_end(fmtArgs);
    this->_code = code;
}
