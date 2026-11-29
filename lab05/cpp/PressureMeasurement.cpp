#include "PressureMeasurement.hpp"

#include <iostream>
#include <utility>

PressureMeasurement::PressureMeasurement()
    : BaseMeasurement{}
{
    std::cout << "PressureMeasurement(): #" << GetNumber() << std::endl;
}

PressureMeasurement::PressureMeasurement(double value, double latitude, double longitude,
                             std::string_view timestamp,
                             std::shared_ptr<GroundStation> station,
                             std::unique_ptr<Instrument> instrument)
    : BaseMeasurement{ value, latitude, longitude, timestamp,
                       std::move(station), std::move(instrument) }
{
    std::cout << "PressureMeasurement(): #" << GetNumber() << std::endl;
}

PressureMeasurement::~PressureMeasurement() noexcept
{
    std::cout << "~PressureMeasurement: #" << GetNumber() << std::endl;
}

bool PressureMeasurement::IsNormal() const
{
    return GetValue() >= 0.0;
}

std::string PressureMeasurement::GetParameter() const
{
    return "pressure";
}

std::string PressureMeasurement::GetUnit() const
{
    return "гПа";
}

std::unique_ptr<BaseMeasurement> PressureMeasurement::Clone() const
{
    // Конструктор копирования самого наследника: тип копии тот же
    return std::make_unique<PressureMeasurement>(*this);
}

// Заменяет метод базового класса полностью, BaseMeasurement::Describe() не вызывается.
// Пользуется protected-методом Header().
std::string PressureMeasurement::Describe() const
{
    return Header() + " (" + FormatNumber(GetValue() * 0.750062) + " мм рт. ст.), станция "
           + GetStationCode();
}

std::string PressureMeasurement::GetKind() const
{
    return "давление";
}

bool PressureMeasurement::NeedsAlert() const
{
    return !IsNormal();
}

std::string PressureMeasurement::GetAlertText() const
{
    return "давление " + FormatNumber(GetValue()) + " " + GetUnit() + " вне нормы";
}
