#pragma once

#include "BaseMeasurement.hpp"
#include "IAlertable.hpp"

class PressureMeasurement : public BaseMeasurement, public IAlertable
{
public:
    PressureMeasurement();
    PressureMeasurement(double value, double latitude, double longitude,
                    std::string_view timestamp,
                    std::shared_ptr<GroundStation> station,
                    std::unique_ptr<Instrument> instrument);

    PressureMeasurement(const PressureMeasurement& other) = default;
    PressureMeasurement(PressureMeasurement&& other) noexcept = default;
    PressureMeasurement& operator=(const PressureMeasurement& other) = default;
    PressureMeasurement& operator=(PressureMeasurement&& other) noexcept = default;
    ~PressureMeasurement() noexcept override;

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
