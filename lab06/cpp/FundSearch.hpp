#pragma once

#include "BaseMeasurement.hpp"

#include <memory>
#include <string_view>
#include <vector>

using Storage = std::vector<std::shared_ptr<BaseMeasurement>>;

// Перегрузка: одно имя действия, разные параметры.
// Версию выбирает компилятор по типу второго аргумента.
// Если ничего не найдено, возвращается пустой указатель.
std::shared_ptr<BaseMeasurement> Find(const Storage& storage, int number);
std::shared_ptr<BaseMeasurement> Find(const Storage& storage, std::string_view parameter);
