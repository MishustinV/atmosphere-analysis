#include "AnomalyDetector.hpp"

#include <stdexcept>
#include <utility>

AnomalyDetector::AnomalyDetector(std::unique_ptr<INormPolicy> policy)
{
    SetPolicy(std::move(policy));
}

void AnomalyDetector::SetPolicy(std::unique_ptr<INormPolicy> policy)
{
    if (!policy)
    {
        throw std::invalid_argument{ "правило нормы не задано" };
    }
    m_policy = std::move(policy);
}

bool AnomalyDetector::IsAnomaly(const BaseMeasurement& measurement) const
{
    return !m_policy->IsNormal(measurement.GetValue());
}

std::string AnomalyDetector::GetPolicyName() const
{
    return m_policy->GetName();
}
