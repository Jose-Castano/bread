#pragma once
#include "Math/Constants.hpp"
#include "Math/Funcs/Abs.hpp"
#include "Math/Funcs/Atan.hpp"


namespace Math::impl
{

// https://en.wikipedia.org/wiki/Atan2#Definition_and_computation
template<typename T>
requires(Core::IsArithmetic<T>)
constexpr T atan2_approx(T y, T x)
{
    if (x == T(0))
    {
        if (y > T(0))
        {
            return PIOverTwo<T>;
        }
        if (y < T(0))
        {
            return -PIOverTwo<T>;
        }
        return T(0);
    }

    if (y == T(0))
    {
        if (x < T(0))
        {
           return PI<T>;
        }
        return T(0);
    }

    T z = Math::atan(y / x);

    if (x > T(0))
    {
        return z;
    }
    else
    {
        if (y > T(0))
        {
            return z + PI<T>;
        }
        else
        {
            return z - PI<T>;
        }
    }
}

}
