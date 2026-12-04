#pragma once

#include <iomanip>
#include <ostream>

// Интервал времени (например, между измерениями потока).
// Значимый класс: хранит секунды, суммы можно складывать, умножать на число и сравнивать.
class Duration
{
private:
    long long m_seconds{ 0 };

public:
    Duration() = default;

    // explicit: число само не превращается в интервал (Duration d = 10; не скомпилируется)
    explicit Duration(long long minutes, int seconds = 0)
        : m_seconds{ minutes * 60 + seconds }
    {
    }

    // Составные операторы - методы: меняют левый объект и возвращают ссылку на него
    Duration& operator+=(Duration other)
    {
        m_seconds += other.m_seconds;
        return *this;
    }

    Duration& operator*=(int count)
    {
        m_seconds *= count;
        return *this;
    }

    // Обычные бинарные операторы - свободные функции: оба операнда равноправны
    friend Duration operator+(Duration left, Duration right)
    {
        left += right;
        return left;
    }

    friend Duration operator*(Duration interval, int count)
    {
        interval *= count;
        return interval;
    }

    // Чтобы работало и 3 * interval
    friend Duration operator*(int count, Duration interval)
    {
        return interval * count;
    }

    // Все шесть сравнений: ==, !=, <, <=, >, >=. Операторы согласованы: оба идут по секундам.
    auto operator<=>(const Duration&) const = default;

    // Вывод: слева поток, а не интервал, поэтому оператор - свободная функция.
    // Ему нужны закрытые секунды, поэтому класс объявляет его другом.
    friend std::ostream& operator<<(std::ostream& out, Duration duration)
    {
        return out << duration.m_seconds / 60 << ":"
                   << std::setw(2) << std::setfill('0') << duration.m_seconds % 60
                   << std::setfill(' ') << " мин";
    }
};
