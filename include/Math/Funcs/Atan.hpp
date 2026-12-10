#pragma once
#include "Math/Constants.hpp"
#include "Math/Funcs/Abs.hpp"
#include "Math/Funcs/Sign.hpp"



namespace Math
{

namespace impl
{
// atan(-x) = -atan(x)
// |x| > 3 => atan(x) = (PI/2) - (1/x)
// polynomial approximation for interval (0, 3)
// ax + b*x*x + c*x*x*x = y = f(x)
// f(0) = 0
// f(1) = arctan(1)
// f(2) = arctan(2)
// f(3) = arctan(3)
// this is a system of equations, solved with cramer's rule
template<typename T>
requires(Core::IsArithmetic<T>)
constexpr T atan_approx(T x)
{
    constexpr T a1 = T(1.1118200043006);
    constexpr T a2 = T(-0.3737208591046);
    constexpr T a3 = T(0.0472990182014);

    const T abs_x = Math::abs(x);
    const T sign_x = Math::sign(x);

    if (abs_x > 3)
    {
        return sign_x * ( PIOverTwo<T> - (1/abs_x) );
    }
    else
    {
        return sign_x * (a1*abs_x + a2*(abs_x*abs_x) + a3*(abs_x*abs_x*abs_x));
    }
}

}

/*
* Compute the atan(x).
* @param r Angle in radians.
* @returns [-PI/2, PI/2]
*/
template<typename T>
requires(Core::IsArithmetic<T>)
[[nodiscard]] constexpr T atan(T x)
{
    return impl::atan_approx<T>(x);
}

}
