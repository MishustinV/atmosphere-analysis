#include "MeasurementRegistry.hpp"

#include <algorithm>
#include <iterator>
#include <stdexcept>
#include <utility>

MeasurementRegistry::MeasurementRegistry(std::string_view stationCode)
    : m_stationCode{ stationCode }
{
}

void MeasurementRegistry::Add(std::unique_ptr<BaseMeasurement> item)
{
    if (!item)
    {
        throw std::invalid_argument{ "нельзя добавить пустое измерение" };
    }
    m_items.push_back(std::move(item));
}

long long MeasurementRegistry::CountFromStation() const
{
    return std::ranges::count_if(m_items, [this](const std::unique_ptr<BaseMeasurement>& item) {
        return item->GetStationCode() == m_stationCode; // this->m_stationCode
    });
}

void MeasurementRegistry::SortByTime()
{
    // Правило отвечает на вопрос «левый строго меньше правого?»
    std::ranges::sort(m_items, [](const std::unique_ptr<BaseMeasurement>& left,
                                  const std::unique_ptr<BaseMeasurement>& right) {
        if (left->GetTimestamp() != right->GetTimestamp())
        {
            return left->GetTimestamp() < right->GetTimestamp();
        }
        return left->GetNumber() < right->GetNumber();
    });
}

void MeasurementRegistry::RemoveAnomalies()
{
    std::erase_if(m_items, [](const std::unique_ptr<BaseMeasurement>& item) {
        return !item->IsNormal();
    });
}

std::vector<MeasurementRecord> MeasurementRegistry::ToRecords() const
{
    std::vector<MeasurementRecord> records;
    records.reserve(m_items.size());
    std::ranges::transform(m_items, std::back_inserter(records),
                           [](const std::unique_ptr<BaseMeasurement>& item) {
        return MeasurementRecord{ item->GetNumber(), item->GetParameter(),
                                  item->GetValue(), item->IsNormal() };
    });
    return records;
}
