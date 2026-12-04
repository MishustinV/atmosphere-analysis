#include "FunctionDetector.hpp"

#include <stdexcept>
#include <utility>

FunctionDetector::FunctionDetector(std::function<bool(double)> rule)
{
    SetRule(std::move(rule));
}

void FunctionDetector::SetRule(std::function<bool(double)> rule)
{
    if (!rule)
    {
        throw std::invalid_argument{ "правило не задано" };
    }
    m_isAnomalous = std::move(rule);
}

bool FunctionDetector::IsAnomaly(const BaseMeasurement& measurement) const
{
    return m_isAnomalous(measurement.GetValue());
}
