#include "error_state.hpp"

#include <stdarg.h>
#include <stdio.h>

using namespace reclausns;

void runtime_error::set(error_code code, const char *format, ...) noexcept
{
    va_list fmtArgs;
    va_start(fmtArgs, format);
    vsnprintf(this->_message, runtime_error::messageLength, format, fmtArgs);
    va_end(fmtArgs);
    this->_code = code;
}
