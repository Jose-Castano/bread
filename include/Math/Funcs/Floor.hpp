#pragma once
#include "Core/Templates.hpp"


namespace Math
{

/*
*  Returns the nearest integer value to 'value' moving to -inf.
*/
template<typename T, typename TestIntegerType = i64>
requires(Core::IsFloatingPoint<T>)
[[nodiscard]] constexpr T floor(T value)
{
    const TestIntegerType i = TestIntegerType(value);

    if (value < 0 && value != static_cast<T>(i))
    {
        return i - 1;
    }
    else
    {
        return i;
    }
}

}
