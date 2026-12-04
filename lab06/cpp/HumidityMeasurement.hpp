#pragma once

#include "BaseMeasurement.hpp"

class HumidityMeasurement final : public BaseMeasurement
{
public:
    HumidityMeasurement();
    HumidityMeasurement(double value, double latitude, double longitude,
                    std::string_view timestamp,
                    std::shared_ptr<GroundStation> station,
                    std::unique_ptr<Instrument> instrument);

    HumidityMeasurement(const HumidityMeasurement& other) = default;
    HumidityMeasurement(HumidityMeasurement&& other) noexcept = default;
    HumidityMeasurement& operator=(const HumidityMeasurement& other) = default;
    HumidityMeasurement& operator=(HumidityMeasurement&& other) noexcept = default;
    ~HumidityMeasurement() noexcept override;

    bool IsNormal() const override;
    std::string GetParameter() const override;
    std::string GetUnit() const override;
    std::unique_ptr<BaseMeasurement> Clone() const override;

    // Скрывает BaseMeasurement::GetKind(), а не переопределяет: метод не виртуальный
    std::string GetKind() const;
};
