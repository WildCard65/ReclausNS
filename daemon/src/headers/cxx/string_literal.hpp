#ifndef __RECLAUSNS_CXX__STRING_LITERAL_HPP__
#define __RECLAUSNS_CXX__STRING_LITERAL_HPP__

#include <cstddef>
#include <cstdint>

namespace internal
{
    template <std::size_t N>
    struct literal_data
    {
        static_assert((N - 1) <= ((SIZE_MAX - 1) / 3), "String literal is too large!");

    public:
        using char_type = char;
        using size_type = std::size_t;

    private:
        static constexpr size_type max_size = (3 * (N - 1)) + 1;

    public:
        constexpr literal_data(const char_type (&str)[N]) noexcept;
        constexpr literal_data(const literal_data &) noexcept = default;
        constexpr literal_data(literal_data &&) noexcept = default;

    public:
        constexpr literal_data &operator=(const literal_data &) noexcept = default;
        constexpr literal_data &operator=(literal_data &&) noexcept = default;

    public:
        constexpr const char_type *data() const noexcept { return _data; }
        constexpr size_type length() const noexcept { return _length; }
        constexpr size_type size() const noexcept { return _size; }
        constexpr size_type capacity() const noexcept { return max_size; }

    public:
        char_type _data[max_size];
        size_type _length, _size;
    };

#ifdef _WIN32
    template <std::size_t N>
    struct wide_literal_data
    {
        static_assert(sizeof(wchar_t) == 2, "wchar_t must be UTF-16!");

    public:
        using char_type = wchar_t;
        using size_type = std::size_t;

    public:
        constexpr wide_literal_data(const char_type (&str)[N]) noexcept;
        constexpr wide_literal_data(const wide_literal_data &) noexcept = default;
        constexpr wide_literal_data(wide_literal_data &&) noexcept = default;

    public:
        constexpr wide_literal_data &operator=(const wide_literal_data &) noexcept = default;
        constexpr wide_literal_data &operator=(wide_literal_data &&) noexcept = default;

    public:
        constexpr const char_type *data() const noexcept { return _data; }
        constexpr size_type length() const noexcept { return _length; }
        constexpr size_type size() const noexcept { return _size; }
        constexpr size_type capacity() const noexcept { return _size; }

    public:
        char_type _data[N];
        size_type _length, _size;
    };
#endif

    template <std::size_t N>
    constexpr literal_data<N>::literal_data(const char_type (&str)[N]) noexcept :
        _data{'\0'}, _length{0}, _size{0}
    {
        constexpr char invalid_seq[] = {'\xEF', '\xBF', '\xBD'};

        for (size_type i = 0; i < N - 1; ++_length)
        {
            const size_type start = i;
            const auto lead = static_cast<unsigned char>(str[i++]);

            size_type trailing = 0;
            unsigned char low = 0x80, high = 0xBF;
            bool valid = lead < 0x80;

            if (lead >= 0xC2 && lead <= 0xF4)
            {
                valid = true;
                trailing = lead < 0xE0 ? 1 : lead < 0xF0 ? 2 : 3;
                switch (lead)
                {
                case 0xE0:
                    low = 0xA0;
                    break;
                case 0xED:
                    high = 0x9F;
                    break;
                case 0xF0:
                    low = 0x90;
                    break;
                case 0xF4:
                    high = 0x8F;
                    break;
                }
            }

            for (; trailing > 0 && i < N - 1; --trailing, ++i)
            {
                const auto next = static_cast<unsigned char>(str[i]);
                if (next < low || next > high)
                    break;

                low = 0x80;
                high = 0xBF;
            }

            if (valid && trailing == 0)
            {
                for (size_type j = start; j < i; ++j)
                    _data[_size++] = str[j];
            }
            else
            {
                for (char byte : invalid_seq)
                    _data[_size++] = byte;
            }
        }
        ++_size;
    }

#ifdef _WIN32
    template <std::size_t N>
    constexpr wide_literal_data<N>::wide_literal_data(const char_type (&str)[N]) noexcept :
        _data{}, _length{0}, _size{0}
    {
        for (size_type i = 0; i < N - 1; ++_length)
        {
            const char_type unit = str[i++];

            if (unit < 0xD800 || unit > 0xDFFF)
                _data[_size++] = unit;
            else if (unit <= 0xDBFF && i < N - 1 && str[i] >= 0xDC00 && str[i] <= 0xDFFF)
            {
                _data[_size++] = unit;
                _data[_size++] = str[i++];
            }
            else
                _data[_size++] = static_cast<char_type>(0xFFFD);
        }
        ++_size;
    }
#endif
}

template <auto Data>
class string_literal
{
private:
    using data_type = decltype(Data);
public:
    using char_type = typename data_type::char_type;
    using size_type = typename data_type::size_type;

public:
    constexpr const char_type *data() const noexcept { return Data.data(); }
    constexpr size_type length() const noexcept { return Data.length(); }
    constexpr size_type size() const noexcept { return Data.size(); }
    constexpr size_type capacity() const noexcept { return Data.capacity(); }
};

template <internal::literal_data Data>
constexpr auto operator""_sl() noexcept
{
    return string_literal<Data>{};
}

#ifdef _WIN32
template <internal::wide_literal_data Data>
constexpr auto operator""_sl() noexcept
{
    return string_literal<Data>{};
}
#endif

#endif /** __RECLAUSNS_CXX__STRING_LITERAL_HPP__ */
