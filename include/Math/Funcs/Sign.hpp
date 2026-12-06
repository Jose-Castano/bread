#pragma once
#include "Core/Header.hpp"

namespace Math
{

template<typename T>
requires(Core::IsArithmetic<T>)
[[nodiscard]] constexpr T sign(T v)
{
    return v > 0 ? T(1) : v < 0 ? T(-1) : T(0);
}

}
