#pragma once

#include <string>
#include <string_view>

class BaseMeasurement;

// Наземная станция приёма. Одну станцию делят многие измерения.
// Правило нуля: своих операций копирования нет.
class GroundStation
{
private:
    std::string m_code{};

public:
    explicit GroundStation(std::string_view code)
        : m_code{ code }
    {
    }

    const std::string& GetCode() const
    {
        return m_code;
    }

    void Rename(std::string_view code)
    {
        m_code = code;
    }

    // Поиск подстроки в коде станции
    bool Contains(std::string_view part) const;

    // Станция получает текущее измерение (см. BaseMeasurement::SendTo)
    void Receive(const BaseMeasurement& measurement) const;
};
