#pragma once
#include "Math/Constants.hpp"
#include "Math/Funcs/Abs.hpp"
#include "Math/Funcs/Sign.hpp"
#include "Math/Funcs/Sqrt.hpp"


namespace Math::impl
{


// solve linear system x from 0 to 0.7 with step 7/30
//
// x_1 = 1.570796
// x_2 = -1.014433
// x_3 = 0.099606
// x_4 = -0.332659
// only positive x <= 0.7
template<typename T>
requires(Core::IsArithmetic<T>)
constexpr T acos_0_7(T x)
{
    // geogebra absulute error: max|f-g| (0.6200491713778, 0.0011991648461)
    const T a2 = T(-1.014433);
    const T a3 = T(0.099606);
    const T a4 = T(-0.332659);

    return PIOverTwo<T> + x * (a2 + x * (a3 + a4*x));
}


// acos(-x) = -acos(x)
// from 0 - 0.7
// acos_0_7
//
// for |x| > 0.7
// PI - 2*acos( sqrt((1 - x)/2) )
template<typename T>
requires(Core::IsArithmetic<T>)
constexpr T acos_approx(T x)
{
    const T abs_x = Math::abs(x);

    if (abs_x <= T(0.7))
    {
        T value = acos_0_7(abs_x);
        if (x < 0)
        {
            value = PI<T> - value;
        }

        return value;
    }
    else
    {
        // image of u is [0, 0.38] approx
        const T u = Math::sqrt((1-abs_x)/2);
        T value = (PI<T> - 2*acos_0_7(u));
        if (x < 0)
        {
            value = PI<T> - value;
        }

        return value;
    }
}


}
