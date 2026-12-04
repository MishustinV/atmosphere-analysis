#pragma once

#include "BaseMeasurement.hpp"
#include "INormPolicy.hpp"

#include <memory>
#include <string>

// Детектор аномалий. Сам не знает, что считать нормой: поручает это объекту поведения.
// Правило нуля: единственное поле само управляет памятью (класс можно перемещать, копировать нельзя).
class AnomalyDetector
{
private:
    std::unique_ptr<INormPolicy> m_policy{};

public:
    // Статическое конфигурирование: правило задаётся при создании
    explicit AnomalyDetector(std::unique_ptr<INormPolicy> policy);

    // Динамическое конфигурирование: правило можно заменить во время работы
    void SetPolicy(std::unique_ptr<INormPolicy> policy);

    bool IsAnomaly(const BaseMeasurement& measurement) const;
    std::string GetPolicyName() const;
};
