#pragma once

#include <string>
#include <string_view>

// Прибор, которым сделано измерение.
// Правило нуля: все поля сами умеют копироваться, своих операций копирования нет.
class Instrument
{
private:
    std::string m_name{};
    double m_accuracy{ 0.0 };

public:
    Instrument(std::string_view name, double accuracy)
        : m_name{ name }
        , m_accuracy{ accuracy }
    {
    }

    const std::string& GetName() const
    {
        return m_name;
    }

    double GetAccuracy() const
    {
        return m_accuracy;
    }

    void Calibrate(double accuracy)
    {
        m_accuracy = accuracy;
    }
};
