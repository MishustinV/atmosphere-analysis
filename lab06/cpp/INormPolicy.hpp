#pragma once

#include <string>

// Интерфейс объекта поведения: что считать нормой для значения.
class INormPolicy
{
public:
    virtual ~INormPolicy() noexcept = default;

    virtual bool IsNormal(double value) const = 0;
    virtual std::string GetName() const = 0;
};
