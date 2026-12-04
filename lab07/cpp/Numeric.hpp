#pragma once

#include <concepts>

// Концепт: тип - целое или число с плавающей точкой
template <typename T>
concept Numeric = std::integral<T> || std::floating_point<T>;
