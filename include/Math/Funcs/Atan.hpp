#pragma once
#include "Math/Constants.hpp"
#include "Math/Funcs/Abs.hpp"
#include "Math/Funcs/Sign.hpp"



namespace Math::impl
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

    if(abs_x > 3)
    {
        if(x > 0)
        {
            return (PIOverTwo<T> - (1/x));
        }
        else
        {
            return (-PIOverTwo<T> - (1/x));
        }
    }
    else
    {
        return Math::sign(x) * (a1*x + a2*(x*x) + a3*(x*x*x));
    }
}

}
