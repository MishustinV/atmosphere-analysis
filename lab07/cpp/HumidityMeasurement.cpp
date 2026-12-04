#include "HumidityMeasurement.hpp"

#include <iostream>
#include <utility>

HumidityMeasurement::HumidityMeasurement()
    : BaseMeasurement{}
{
    std::cout << "HumidityMeasurement(): #" << GetNumber() << std::endl;
}

HumidityMeasurement::HumidityMeasurement(double value, double latitude, double longitude,
                             std::string_view timestamp,
                             std::shared_ptr<GroundStation> station,
                             std::unique_ptr<Instrument> instrument)
    : BaseMeasurement{ value, latitude, longitude, timestamp,
                       std::move(station), std::move(instrument) }
{
    std::cout << "HumidityMeasurement(): #" << GetNumber() << std::endl;
}

HumidityMeasurement::~HumidityMeasurement() noexcept
{
    std::cout << "~HumidityMeasurement: #" << GetNumber() << std::endl;
}

bool HumidityMeasurement::IsNormal() const
{
    return GetValue() >= 0.0 && GetValue() <= 100.0;
}

std::string HumidityMeasurement::GetParameter() const
{
    return "humidity";
}

std::string HumidityMeasurement::GetUnit() const
{
    return "%";
}

std::unique_ptr<BaseMeasurement> HumidityMeasurement::Clone() const
{
    // Конструктор копирования самого наследника: тип копии тот же
    return std::make_unique<HumidityMeasurement>(*this);
}

std::string HumidityMeasurement::GetKind() const
{
    return "влажность";
}
