#pragma once
#include "Core/Header.hpp"

namespace Math
{

/*
* Return the sign of a number, 1: v >= 0, -1 otherwise
*/
template<typename T>
requires(Core::IsArithmetic<T>)
[[nodiscard]] constexpr T sign(T value)
{
    return value >= 0 ? T(1) : T(-1);
}

}
