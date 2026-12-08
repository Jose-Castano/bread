#pragma once
#include "Math/Funcs/Abs.hpp"
#include "Platform/instrinsics.h"


namespace Math
{

// https://en.wikipedia.org/wiki/Square_root_algorithms#Heron's_method
template<typename T, T tolerance = T(1e-10)>
requires(Core::IsFloatingPoint<T>)
[[nodiscard]] constexpr T sqrt(const T x)
{
#if BREAD_ENABLE_INTRISICS
    if !consteval
    {
        return PlatformIntrisics::sqrt(x);
    }
#endif

    if (x == T(0))
    {
        return x;
    }

    T x_n = x;

    while (true)
    {
        const T root = T(0.5) * (x_n + (x / x_n));

        // the difference between the new one and the last one becomes smaller with each iteration
        if (Math::abs(root - x_n) < tolerance)
        {
            return root;
        }

        x_n = root;
    }
}

}
