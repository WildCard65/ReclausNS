#include <stdint.h>
#include <malloc.h>

#include "config.hpp"
#include "cxx_alloc.hpp"

#ifdef __STDCPP_DEFAULT_NEW_ALIGNMENT__
static constexpr size_t default_alignment = __STDCPP_DEFAULT_NEW_ALIGNMENT__;
#else
static constexpr size_t default_alignment = alignof(long long);
#endif

static size_t size_of_alignment(size_t bytes, size_t alignment) noexcept
{
    // 0 sized allocation returns a valid pointer of 1 x alignment.
    if (!bytes)
        return alignment;

    auto mask = alignment - 1;
    if (bytes > (SIZE_MAX - mask))
        return 0;

    return (bytes + mask) & ~mask;
}

static void *do_allocate(size_t bytes, size_t alignment) noexcept
{
    bytes = size_of_alignment(bytes, alignment);
    if (!bytes)
        return nullptr; // Error value.
#ifdef HAVE_ALIGNED_ALLOC
    return aligned_alloc(alignment, bytes);
#elif defined(HAVE__ALIGNED_MALLOC)
    return _aligned_malloc(bytes, alignment);
#else
    return malloc(bytes); // Bytes is a multiple of alignment anyway.
#endif
}

static void do_deallocate(void *ptr) noexcept
{
    if (!ptr)
        return;

#ifdef HAVE__ALIGNED_FREE
    _aligned_free(ptr);
#else
    free(ptr);
#endif
}

void *operator new(size_t bytes) noexcept { return do_allocate(bytes, default_alignment); }
void *operator new(size_t bytes, std::align_val_t alignment) noexcept { return do_allocate(bytes, static_cast<size_t>(alignment)); }

void *operator new[](size_t bytes) noexcept { return do_allocate(bytes, default_alignment); }
void *operator new[](size_t bytes, std::align_val_t alignment) noexcept { return do_allocate(bytes, static_cast<size_t>(alignment)); }

void operator delete(void *ptr) noexcept { do_deallocate(ptr); }
void operator delete(void *ptr, size_t, std::align_val_t) noexcept { do_deallocate(ptr); }
void operator delete(void *ptr, std::align_val_t) noexcept { do_deallocate(ptr); }

void operator delete[](void *ptr) noexcept { do_deallocate(ptr); }
void operator delete[](void *ptr, size_t, std::align_val_t) noexcept { do_deallocate(ptr); }
void operator delete[](void *ptr, std::align_val_t) noexcept { do_deallocate(ptr); }
