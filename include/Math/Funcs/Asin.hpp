#pragma once
#include "Math/Constants.hpp"
#include "Math/Funcs/Abs.hpp"
#include "Math/Funcs/Sign.hpp"
#include "Math/Funcs/Sqrt.hpp"


namespace Math::impl
{

// solve linear system x from 0 to 0.7 with step 7/30
//
// x_1 = 1.014289
// x_2 = -0.098679
// x_3 = 0.331334
// only positive x <= 0.7
template<typename T>
requires(Core::IsArithmetic<T>)
constexpr T asin_0_7(T x)
{
    // geogebra absulute error: max|f-g| (0.6179108119505, 0.0011509689792)
    const T a1 = T(1.014289);
    const T a2 = T(-0.098679);
    const T a3 = T(0.331334);

    return x * (a1 + x*(a2 + a3*x));
}

// asin(-x) = -asin(x)
// from 0 - 0.7
// asin_0_7
//
// for |x| > 0.7
// PI/2 - 2*asin( sqrt((1 - x)/2) )
template<typename T>
requires(Core::IsArithmetic<T>)
constexpr T asin_approx(T x)
{
    const T abs_x = Math::abs(x);
    const T sign_x = Math::sign(x);

    if (abs_x <= T(0.7))
    {
        return sign_x * asin_0_7(abs_x);
    }
    else
    {
        // image of u is [0, 0.38] approx
        const T u = Math::sqrt((1-abs_x)/2);
        return sign_x * (PIOverTwo<T> - 2*asin_0_7(u));
    }
}

}
