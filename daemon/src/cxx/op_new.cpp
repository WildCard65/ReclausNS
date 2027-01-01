#include <cstddef>
#include <new>

#include "mimalloc.h"

#ifndef __STDCPP_DEFAULT_NEW_ALIGNMENT__
#  ifdef _WIN32
#    ifdef _WIN64
static constinit const std::size_t default_align = 16u;
#    else
static constinit const std::size_t default_align = 8u;
#    endif
#  else
static constinit const std::size_t default_align = 16u;
#  endif
#else
static constinit const std::size_t default_align = static_cast<std::size_t>(__STDCPP_DEFAULT_NEW_ALIGNMENT__);
#endif

static size_t as_pow_of_two(std::size_t value)
{
    if (!value)
         return 1;
    if ((value & (value - 1)) == 0)
        return value;
    if (value > (SIZE_MAX / 2 + 1))
        return 0;

    std::size_t next = 1;
    while (value > next)
        next <<= 1;

    return next;
}

static size_t clamp_to_multiple(std::size_t value, std::size_t multiple) noexcept
{
    if (!multiple)
        return 0;
    if (!value)
        return multiple;

    auto mask = multiple - 1;
    if (value > (SIZE_MAX - mask))
        return 0;

    return (value + mask) & ~mask;
}

[[nodiscard]] static void *do_allocation(std::size_t bytes, std::size_t alignment) noexcept
{
    alignment = as_pow_of_two(alignment);
    if (!alignment)
        return nullptr;

    bytes = clamp_to_multiple(bytes, alignment);
    if (!bytes)
        return nullptr;

    std::new_handler handler = nullptr;
    for (;;)
    {
        void *ptr = mi_malloc_aligned(bytes, alignment);
        if (ptr)
            return ptr;

        handler = std::get_new_handler();
        if (!handler)
            return nullptr;
        handler();
    }
}

[[nodiscard]] void *operator new(std::size_t n) { return do_allocation(n, default_align); }
[[nodiscard]] void *operator new[](std::size_t n) { return do_allocation(n, default_align); }

[[nodiscard]] void *operator new(std::size_t n, std::align_val_t al) { return do_allocation(n, static_cast<std::size_t>(al)); }
[[nodiscard]] void *operator new[](std::size_t n, std::align_val_t al) { return do_allocation(n, static_cast<std::size_t>(al)); }

[[nodiscard]] void *operator new(std::size_t n, const std::nothrow_t &) noexcept { return do_allocation(n, default_align); }
[[nodiscard]] void *operator new[](std::size_t n, const std::nothrow_t &) noexcept { return do_allocation(n, default_align); }

[[nodiscard]] void *operator new(std::size_t n, std::align_val_t al, const std::nothrow_t &) noexcept { return do_allocation(n, static_cast<std::size_t>(al)); }
[[nodiscard]] void *operator new[](std::size_t n, std::align_val_t al, const std::nothrow_t &) noexcept { return do_allocation(n, static_cast<std::size_t>(al)); }

// ---- delete ----
void operator delete(void *p) noexcept { mi_free_sized(p, 0); }
void operator delete[](void *p) noexcept { mi_free_sized(p, 0); }

void operator delete(void *p, std::size_t n) noexcept { mi_free_sized(p, n); }
void operator delete[](void *p, std::size_t n) noexcept { mi_free_sized(p, n); }

void operator delete(void *p, std::align_val_t) noexcept { mi_free_sized(p, 0); }
void operator delete[](void *p, std::align_val_t) noexcept { mi_free_sized(p, 0); }

void operator delete(void *p, std::size_t n, std::align_val_t) noexcept { mi_free_sized(p, n); }
void operator delete[](void *p, std::size_t n, std::align_val_t) noexcept { mi_free_sized(p, n); }

void operator delete(void *p, const std::nothrow_t &) noexcept { mi_free_sized(p, 0); }
void operator delete[](void *p, const std::nothrow_t &) noexcept { mi_free_sized(p, 0); }

void operator delete(void *p, std::align_val_t, const std::nothrow_t &) noexcept { mi_free_sized(p, 0); }
void operator delete[](void *p, std::align_val_t, const std::nothrow_t &) noexcept { mi_free_sized(p, 0); }
