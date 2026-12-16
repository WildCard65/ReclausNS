#ifndef __RECLAUSNS_CXX_ALLOC_HPP__
#define __RECLAUSNS_CXX_ALLOC_HPP__

#include <stdlib.h>

namespace std
{
    enum class align_val_t : size_t {};
}

extern void *operator new(size_t bytes) noexcept;
extern void *operator new(size_t bytes, std::align_val_t align) noexcept;

extern void *operator new[](size_t bytes) noexcept;
extern void *operator new[](size_t bytes, std::align_val_t align) noexcept;

extern void operator delete(void *ptr) noexcept;
extern void operator delete(void *ptr, size_t, std::align_val_t) noexcept;
extern void operator delete(void *ptr, std::align_val_t) noexcept;

extern void operator delete[](void *ptr) noexcept;
extern void operator delete[](void *ptr, size_t, std::align_val_t) noexcept;
extern void operator delete[](void *ptr, std::align_val_t) noexcept;

#endif /** __RECLAUSNS_CXX_ALLOC_HPP__ */