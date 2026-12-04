#pragma once

#include "Numeric.hpp"

#include <stdexcept>
#include <vector>

// Доля части от целого в процентах. Принимает только числовые типы.
template <Numeric T>
[[nodiscard]] double Percent(T part, T whole)
{
    if (whole == 0)
    {
        throw std::invalid_argument{ "Percent: whole == 0" };
    }
    return 100.0 * static_cast<double>(part) / static_cast<double>(whole);
}

// Среднее значение набора. Принимает только числовые типы.
template <Numeric T>
[[nodiscard]] double Average(const std::vector<T>& values)
{
    if (values.empty())
    {
        throw std::invalid_argument{ "Average: пустой набор" };
    }
    double sum = 0.0;
    for (const T& value : values)
    {
        sum += static_cast<double>(value);
    }
    return sum / static_cast<double>(values.size());
}
