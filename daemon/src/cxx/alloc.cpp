#include <stdint.h>
#include <stdlib.h>

#include "cxx/config.hpp"
#include "cxx/alloc.hpp"

#ifdef HAVE__ALIGNED_MALLOC
#  include <malloc.h>
#endif

#ifdef __STDCPP_DEFAULT_NEW_ALIGNMENT__
static constexpr size_t default_alignment = __STDCPP_DEFAULT_NEW_ALIGNMENT__;
#else
// Fallback when the compiler does not pre-define __STDCPP_DEFAULT_NEW_ALIGNMENT__,
// derive the default alignment from an appropriate type using alignof.
#  ifdef _MSC_VER
// Windows stddef.h is missing max_align_t
static constexpr size_t default_alignment = alignof(long double);
#  else
static constexpr size_t default_alignment = alignof(max_align_t);
#  endif
#endif

static size_t ensure_alignment(size_t alignment) noexcept
{
    // Return default_alignment if 0 is requested as an alignment.
    if (!alignment)
        return default_alignment;

    size_t align = 1;
    while (align < alignment)
    {
        if (align > (SIZE_MAX >> 1))
            return 0; // An alignment of 0 is considered "invalid", allocator returns nullptr.
        align <<= 1;
    }
    return align;
}

static size_t round_up_to_multiple(size_t value, size_t multiple) noexcept
{
    // An allocation of 0 bytes is allowed, but is secretly the size of the requested alignment.
    if (!value)
        return multiple;

    size_t mask = multiple - 1;
    if (value > (SIZE_MAX - mask))
        return 0;

    return (value + mask) & ~mask;
}

// Note: Win32 is so far the only platform that has _aligned_malloc and its destructor, _aligned_free
// We check if both are available, and not use them if either is missing.
static void *do_allocation(size_t bytes, size_t alignment) noexcept
{
    alignment = ensure_alignment(alignment);
    if (!alignment)
        return nullptr;

    bytes = round_up_to_multiple(bytes, alignment);
    if (!bytes)
        return nullptr;

#if defined(HAVE_ALIGNED_ALLOC)
    return aligned_alloc(alignment, bytes);
#elif defined(HAVE__ALIGNED_MALLOC)
    return _aligned_malloc(bytes, alignment);
#else
#  if defined(HAVE_POSIX_MEMALIGN)
    alignment = round_up_to_multiple(alignment, sizeof(void*));
    if (!alignment)
        return nullptr;

    void *ptr = nullptr;
    int err = posix_memalign(&ptr, alignment, bytes);
    if (err)
        return nullptr;
    return ptr;
#  else
    bytes = round_up_to_multiple(bytes, default_alignment);
    if (!bytes)
        return nullptr;

    return malloc(bytes);
#  endif
#endif
}

static void do_deallocation(void *ptr) noexcept
{
    if (!ptr)
        return;

#ifdef HAVE__ALIGNED_MALLOC
    _aligned_free(ptr);
#else
    free(ptr);
#endif
}

void *operator new(size_t bytes) noexcept { return do_allocation(bytes, default_alignment); }
void *operator new[](size_t bytes) noexcept { return do_allocation(bytes, default_alignment); }

void *operator new(size_t bytes, std::align_val_t alignment) noexcept { return do_allocation(bytes, static_cast<size_t>(alignment)); }
void *operator new[](size_t bytes, std::align_val_t alignment) noexcept { return do_allocation(bytes, static_cast<size_t>(alignment)); }

void operator delete(void *ptr) noexcept { do_deallocation(ptr); }
void operator delete[](void *ptr) noexcept { do_deallocation(ptr); }

void operator delete(void *ptr, size_t) noexcept { do_deallocation(ptr); }
void operator delete[](void *ptr, size_t) noexcept { do_deallocation(ptr); }

void operator delete(void *ptr, std::align_val_t) noexcept { do_deallocation(ptr); }
void operator delete[](void *ptr, std::align_val_t) noexcept { do_deallocation(ptr); }

void operator delete(void *ptr, size_t, std::align_val_t) noexcept { do_deallocation(ptr); }
void operator delete[](void *ptr, size_t, std::align_val_t) noexcept { do_deallocation(ptr); }
