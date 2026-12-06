#pragma once
#include "Math/Funcs/Sin.hpp"
#include "Math/Funcs/Cos.hpp"
#include "Platform/instrinsics.h"


namespace Math::impl
{

template<typename T>
requires(Core::IsArithmetic<T>)
constexpr void sincos(T* s, T* c, T rads)
{
    *s = sin<T>(rads);
    *c = cos<T>(rads);
}

}
