#ifndef __RECLAUSNS_CXX__ALLOC_HPP__
#define __RECLAUSNS_CXX__ALLOC_HPP__

#include <stddef.h>

namespace std
{
    // Redefine std::align_val_t in-case any compilers mandate its existence.
    // We do not use the C++ STL at all, nor any compiler supplied C++ runtime.
    enum class align_val_t : size_t {};
}

extern void *operator new(size_t bytes) noexcept;
extern void *operator new[](size_t bytes) noexcept;

extern void *operator new(size_t bytes, std::align_val_t alignment) noexcept;
extern void *operator new[](size_t bytes, std::align_val_t alignment) noexcept;

extern void operator delete(void *ptr) noexcept;
extern void operator delete[](void *ptr) noexcept;

extern void operator delete(void *ptr, size_t bytes) noexcept;
extern void operator delete[](void *ptr, size_t bytes) noexcept;

extern void operator delete(void *ptr, std::align_val_t alignment) noexcept;
extern void operator delete[](void *ptr, std::align_val_t alignment) noexcept;

extern void operator delete(void *ptr, size_t bytes, std::align_val_t alignment) noexcept;
extern void operator delete[](void *ptr, size_t bytes, std::align_val_t alignment) noexcept;

#endif /** __RECLAUSNS_CXX__ALLOC_HPP__ */
