#include "TemperatureMeasurement.hpp"

#include <iostream>
#include <utility>

TemperatureMeasurement::TemperatureMeasurement()
    : BaseMeasurement{}
{
    std::cout << "TemperatureMeasurement(): #" << GetNumber() << std::endl;
}

TemperatureMeasurement::TemperatureMeasurement(double value, double latitude, double longitude,
                             std::string_view timestamp,
                             std::shared_ptr<GroundStation> station,
                             std::unique_ptr<Instrument> instrument)
    : BaseMeasurement{ value, latitude, longitude, timestamp,
                       std::move(station), std::move(instrument) }
{
    std::cout << "TemperatureMeasurement(): #" << GetNumber() << std::endl;
}

TemperatureMeasurement::~TemperatureMeasurement() noexcept
{
    std::cout << "~TemperatureMeasurement: #" << GetNumber() << std::endl;
}

bool TemperatureMeasurement::IsNormal() const
{
    return GetValue() >= -273.15 && GetValue() <= 100.0;
}

std::string TemperatureMeasurement::GetParameter() const
{
    return "temperature";
}

std::string TemperatureMeasurement::GetUnit() const
{
    return "°C";
}

std::unique_ptr<BaseMeasurement> TemperatureMeasurement::Clone() const
{
    // Конструктор копирования самого наследника: тип копии тот же
    return std::make_unique<TemperatureMeasurement>(*this);
}

// Дополняет метод базового класса: сначала вызывает BaseMeasurement::Describe()
std::string TemperatureMeasurement::Describe() const
{
    return BaseMeasurement::Describe() + ", " + FormatNumber(GetValue() + 273.15) + " K";
}

std::string TemperatureMeasurement::GetKind() const
{
    return "температура";
}

bool TemperatureMeasurement::NeedsAlert() const
{
    return !IsNormal();
}

std::string TemperatureMeasurement::GetAlertText() const
{
    return "температура " + FormatNumber(GetValue()) + " " + GetUnit() + " вне нормы";
}
