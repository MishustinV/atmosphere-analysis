#pragma once

#include "BaseMeasurement.hpp"

#include <functional>

// Детектор аномалий, у которого правило хранится в std::function и задаётся лямбдой.
// Сравните с AnomalyDetector из ЛР 5: там правило было объектом интерфейса INormPolicy.
class FunctionDetector
{
private:
    std::function<bool(double)> m_isAnomalous{}; // принимает значение, возвращает «аномалия»

public:
    explicit FunctionDetector(std::function<bool(double)> rule);

    void SetRule(std::function<bool(double)> rule);

    [[nodiscard]] bool IsAnomaly(const BaseMeasurement& measurement) const;
};
