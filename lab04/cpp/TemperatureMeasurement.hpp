#pragma once

#include "BaseMeasurement.hpp"

class TemperatureMeasurement : public BaseMeasurement
{
public:
    TemperatureMeasurement();
    TemperatureMeasurement(double value, double latitude, double longitude,
                    std::string_view timestamp,
                    std::shared_ptr<GroundStation> station,
                    std::unique_ptr<Instrument> instrument);

    TemperatureMeasurement(const TemperatureMeasurement& other) = default;
    TemperatureMeasurement(TemperatureMeasurement&& other) noexcept = default;
    TemperatureMeasurement& operator=(const TemperatureMeasurement& other) = default;
    TemperatureMeasurement& operator=(TemperatureMeasurement&& other) noexcept = default;
    ~TemperatureMeasurement() override;

    bool IsNormal() const override;
    std::string GetParameter() const override;
    std::string GetUnit() const override;
    std::unique_ptr<BaseMeasurement> Clone() const override;
    std::string Describe() const override;
};
