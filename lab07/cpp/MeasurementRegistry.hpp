#pragma once

#include "BaseMeasurement.hpp"
#include "MeasurementRecord.hpp"

#include <memory>
#include <string>
#include <string_view>
#include <vector>

// Реестр измерений одной станции. Владеет измерениями разных классов иерархии:
// в контейнере лежат умные указатели на базовый класс.
class MeasurementRegistry
{
private:
    std::string m_stationCode{};
    std::vector<std::unique_ptr<BaseMeasurement>> m_items{};

public:
    explicit MeasurementRegistry(std::string_view stationCode);

    void Add(std::unique_ptr<BaseMeasurement> item);

    [[nodiscard]] const std::vector<std::unique_ptr<BaseMeasurement>>& GetItems() const
    {
        return m_items;
    }

    // Лямбда с захватом [this]: читает поле m_stationCode
    [[nodiscard]] long long CountFromStation() const;

    // std::ranges::sort с лямбдой-правилом сравнения (по времени, затем по номеру)
    void SortByTime();

    // std::erase_if: удаляет измерения и уничтожает их (деструктор виртуальный)
    void RemoveAnomalies();

    // std::ranges::transform: измерения -> простые копируемые записи
    [[nodiscard]] std::vector<MeasurementRecord> ToRecords() const;
};
