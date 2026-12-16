#ifndef __RECLAUSNS_UNICODE_HPP__
#define __RECLAUSNS_UNICODE_HPP__

#include "error.hpp"

extern char *from_utf16_to_utf8(const wchar_t *str, reclausns::error &error) noexcept;
extern wchar_t *from_utf8_to_utf16(const char *str, reclausns::error &error) noexcept;

#endif /** __RECLAUSNS_UNICODE_HPP__ */
