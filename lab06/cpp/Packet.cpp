#include "Packet.hpp"
#include "DomainErrors.hpp"
#include <iostream>

Packet::Packet(const std::string& id, std::size_t maxCapacity)
    : m_id{ id }, m_maxCapacity{ maxCapacity }
{
    std::cout << "Packet создан: " << m_id << std::endl;
}

Packet::~Packet() noexcept
{
    std::cout << "Packet уничтожен: " << m_id
              << " (измерения остаются живы)" << std::endl;
}

void Packet::AddMeasurement(const std::shared_ptr<BaseMeasurement>& measurement)
{
    // Все проверки идут до изменения пакета: при исключении пакет остаётся прежним
    // (строгая гарантия безопасности).
    if (!measurement)
    {
        throw std::invalid_argument{ "нельзя добавить пустое измерение" };
    }
    if (m_measurements.size() >= m_maxCapacity)
    {
        throw PacketFullError{ m_id, m_maxCapacity };
    }
    m_measurements.emplace_back(measurement);
}

bool Packet::RemoveMeasurement(const std::shared_ptr<BaseMeasurement>& measurement)
{
    if (!measurement)
    {
        return false;
    }
    for (auto it = m_measurements.begin(); it != m_measurements.end(); ++it)
    {
        if (it->lock() == measurement)
        {
            m_measurements.erase(it);
            return true;
        }
    }
    return false;
}

void Packet::Print() const
{
    std::cout << "Пакет " << m_id << " содержит " << m_measurements.size()
              << " измерений:" << std::endl;
    for (const std::weak_ptr<BaseMeasurement>& weak : m_measurements)
    {
        if (std::shared_ptr<BaseMeasurement> measurement = weak.lock())
        {
            std::cout << measurement->Describe() << std::endl;
        }
        else
        {
            std::cout << "Измерение уничтожено (пакет им не владел)" << std::endl;
        }
    }
}
