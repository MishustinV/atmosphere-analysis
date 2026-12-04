#pragma once

#include <ostream>
#include <string>

// Запись об измерении для обработки алгоритмами: простая копируемая структура.
// Сами измерения (иерархия BaseMeasurement) копировать нельзя: они лежат в unique_ptr.
struct MeasurementRecord
{
    int number{ 0 };
    std::string parameter{};
    double value{ 0.0 };
    bool normal{ true };
};

inline std::ostream& operator<<(std::ostream& out, const MeasurementRecord& record)
{
    return out << "#" << record.number << " " << record.parameter << "=" << record.value
               << (record.normal ? "" : " (аномалия)");
}
