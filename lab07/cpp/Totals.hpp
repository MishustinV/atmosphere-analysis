#pragma once

#include <numeric>
#include <span>

// std::span: одна функция принимает и вектор, и массив, и часть любого из них.
// Ничем не владеет и ничего не копирует.
inline double SumOf(std::span<const double> values)
{
    return std::accumulate(values.begin(), values.end(), 0.0);
}
