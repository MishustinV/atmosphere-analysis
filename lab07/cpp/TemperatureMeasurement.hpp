#pragma once

#include "BaseMeasurement.hpp"
#include "IAlertable.hpp"

class TemperatureMeasurement : public BaseMeasurement, public IAlertable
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
    ~TemperatureMeasurement() noexcept override;

    bool IsNormal() const override;
    std::string GetParameter() const override;
    std::string GetUnit() const override;
    std::unique_ptr<BaseMeasurement> Clone() const override;

    // Скрывает BaseMeasurement::GetKind(), а не переопределяет: метод не виртуальный
    std::string GetKind() const;

    bool NeedsAlert() const override;
    std::string GetAlertText() const override;
    std::string Describe() const override;
};
