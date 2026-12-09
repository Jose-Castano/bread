#pragma once
#include "Core/Header.hpp"

#include "Math/Funcs/Abs.hpp"
#include "Math/Funcs/Acos.hpp"
#include "Math/Funcs/Asin.hpp"
#include "Math/Funcs/Atan.hpp"
#include "Math/Funcs/Atan2.hpp"
#include "Math/Funcs/Cos.hpp"
#include "Math/Funcs/Floor.hpp"
#include "Math/Funcs/Log2.hpp"
#include "Math/Funcs/Pow.hpp"
#include "Math/Funcs/Sin.hpp"
#include "Math/Funcs/SinCos.hpp"
#include "Math/Funcs/Sqrt.hpp"
#include "Math/Funcs/Tan.hpp"


namespace Math
{

/*
* Returns the integer part of 'value'.
* @tparam Result Integer target.
*/
template<typename Result, typename T>
requires(Core::IsInteger<Result> && Core::IsFloatingPoint<T>)
[[nodiscard]] constexpr Result trunc(T value)
{
    return Result(value);
}

/*
* Returns the fractional part of 'value'
*/
template<typename T>
requires(Core::IsFloatingPoint<T>)
[[nodiscard]] constexpr T frac(T value)
{
    i64 t = trunc<i64>(value);
    return value - T(t);
}

/*
*  Returns the nearest integer value to 'value' moving to +inf.
*/
template<typename T, typename TestIntegerType = i64>
requires(Core::IsArithmetic<T>)
[[nodiscard]] constexpr T ceil(T x)
{
    const TestIntegerType xi = TestIntegerType(x);

    if (x == xi)
    {
        return T(xi);
    }
    else if (x < 0)
    {
        return T(xi);
    }
    else
    {
        return T(xi + 1);
    }
}

/*
*  Returns the nearest integer value to 'value' +/- 0.5.
*/
template<typename Result, typename T>
requires(Core::IsInteger<Result> && Core::IsFloatingPoint<T>)
[[nodiscard]] constexpr Result round(T value)
{
    if (value >= 0)
    {
        return floor(value + T(0.5));
    }
    else
    {
        return ceil(value - T(0.5));
    }
}

/*
*  Returns a value that is in the range ['min', 'max'], otherwise return the same value.
* @param value Any value.
* @param min Minimum value.
* @param max Maximum value.
*/
template<typename T>
requires(Core::IsArithmetic<T>)
[[nodiscard]] constexpr T clamp(T value, T min, T max)
{
    return value < min ? min
        : value > max ? max
        : value;
}

template<typename T>
requires(Core::IsArithmetic<T>)
[[nodiscard]] constexpr T dist(T a, T b)
{
    return ::Math::abs(b - a);
}

template<typename T>
requires(Core::IsArithmetic<T>)
[[nodiscard]] constexpr T next_pow2(const T n)
{
    if (n == 0)
    {
        return 1;
    }

    T p = 1;
    while (p < n)
    {
        p *= 2;
    }

    return p;
}

/*
*  Returns the minimum number in the pack list, at least one number is expected
*/
template<typename T, typename... TArgs>
requires(Core::IsArithmetic<T> && (Core::IsArithmetic<TArgs> && ...))
[[nodiscard]] constexpr T min(T a, TArgs... args)
{
    if constexpr(sizeof...(args) == 0)
    {
        return a;
    }
    else
    {
        T b = min<T>(args...);
        return a < b ? a : b;
    }
}

/*
*  Returns the maximum number in the pack list, at least one number is expected
*/
template<typename T, typename... TArgs>
requires(Core::IsArithmetic<T> && (Core::IsArithmetic<TArgs> && ...))
[[nodiscard]] constexpr T max(T a, TArgs... args)
{
    if constexpr(sizeof...(args) == 0)
    {
        return a;
    }
    else
    {
        T b = max<T>(args...);
        return a > b ? a : b;
    }
}

/*
* Performs linear interpolation.
* @param start Start position.
* @param end End position.
* @param step Step Amount.
*/
template<typename T>
requires(Core::IsArithmetic<T>)
[[nodiscard]] constexpr T lerp(const T start, const T end, const T step)
{
    return start + (end - start) * step;
}

// Mod

template<typename T>
requires(Core::IsArithmetic<T>)
[[nodiscard]] constexpr T mod(T a, T b)
{
    if constexpr(Core::IsInteger<T>)
    {
        return a % b;
    }
    else
    {
        return a - (trunc<i64>(a / b) * b);
    }
}

/*
* Converts degrees to radians.
* @param deg Degree Value
*/
template<typename T>
requires(Core::IsArithmetic<T>)
[[nodiscard]] constexpr T rads(const T deg)
{
    return (PI<T> / T(180)) * deg;
}

/*
* Converts radians to degrees.
* @param rads Radian value.
*/
template<typename T>
requires(Core::IsArithmetic<T>)
[[nodiscard]] constexpr T degrees(const T rads)
{
    return (T(180) / PI<T>) * rads;
}

/*
* Compute the sine(x).
* @param r Angle in radians.
*/
template<typename T>
requires(Core::IsArithmetic<T>)
[[nodiscard]] constexpr T sin(T rads)
{
    return impl::sin<T>(rads);
}

/*
* Compute the cosine(x).
* @param r Angle in radians.
*/
template<typename T>
requires(Core::IsArithmetic<T>)
[[nodiscard]] constexpr T cos(T rads)
{
    return impl::cos<T>(rads);
}

template<typename T>
requires(Core::IsArithmetic<T>)
constexpr void sincos(T* s, T* c, T rads)
{
    impl::sincos<T>(s, c, rads);
}

/*
* Compute the tan(x).
* @param r Angle in radians.
*/
template<typename T>
requires(Core::IsArithmetic<T>)
[[nodiscard]] constexpr T tan(T rads)
{
    return impl::tan_approx<T>(rads);
}

/*
* Compute the asin(x).
* @param r Angle in radians.
*/
template<typename T>
requires(Core::IsArithmetic<T>)
[[nodiscard]] constexpr T asin(T rads)
{
    DebugAssert(rads >= -1 and rads <= 1, "out of domain");
    return impl::asin_approx(rads);
}

/*
* Compute the acos(x).
* @param r Angle in radians.
*/
template<typename T>
requires(Core::IsArithmetic<T>)
[[nodiscard]] constexpr T acos(T rads)
{
    DebugAssert(rads >= -1 and rads <= 1, "out of domain");
    return impl::acos_approx(rads);
}

template<typename T>
requires(Core::IsArithmetic<T>)
[[nodiscard]] constexpr T atan(T x)
{
    return impl::atan_approx<T>(x);
}

template<typename T>
requires(Core::IsArithmetic<T>)
[[nodiscard]] constexpr T atan2(T y, T x)
{
    return impl::atan2_approx<T>(y, x);
}

}
