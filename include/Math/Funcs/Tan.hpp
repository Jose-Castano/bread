#pragma once
#include "Math/Funcs/Sin.hpp"
#include "Math/Funcs/Cos.hpp"

namespace Math::impl
{

template<typename T>
requires(Core::IsArithmetic<T>)
T tan_approx(T x)
{
    return sin_approx(x)/cos_approx(x);
}

}
