#pragma once
#include "Core/Templates.hpp"


namespace Core
{

template<typename T>
requires(Core::IsInteger<T>)
struct CharT
{
    using Type = T;

    static constexpr bool is_digit(Type c)
    {
        return c >= T('0') && c <= T('9');
    }
};

using Char8 = CharT<u8>;

}
