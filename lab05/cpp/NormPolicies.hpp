#pragma once

#include "INormPolicy.hpp"

// Условная норма температуры у поверхности Земли, °C
class TroposphereNorm : public INormPolicy
{
private:
    static constexpr double MIN_VALUE = -90.0;
    static constexpr double MAX_VALUE = 60.0;

public:
    bool IsNormal(double value) const override
    {
        return value >= MIN_VALUE && value <= MAX_VALUE;
    }

    std::string GetName() const override
    {
        return "тропосфера";
    }
};

// Условная норма температуры в стратосфере, °C
class StratosphereNorm : public INormPolicy
{
private:
    static constexpr double MIN_VALUE = -80.0;
    static constexpr double MAX_VALUE = 0.0;

public:
    bool IsNormal(double value) const override
    {
        return value >= MIN_VALUE && value <= MAX_VALUE;
    }

    std::string GetName() const override
    {
        return "стратосфера";
    }
};
