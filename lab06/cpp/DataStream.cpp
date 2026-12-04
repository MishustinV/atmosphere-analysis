#include "DataStream.hpp"
#include <iostream>

DataStream::DataStream(const std::string& satelliteName, std::size_t maxPackets)
    : m_satelliteName{ satelliteName }, m_maxPackets{ maxPackets }
{
    std::cout << "DataStream создан для спутника: " << m_satelliteName << std::endl;
}

DataStream::~DataStream() noexcept
{
    std::cout << "DataStream уничтожен: " << m_satelliteName
              << " (все пакеты уничтожены вместе с ним)" << std::endl;
}

void DataStream::AddPacket(const Packet& packet)
{
    if (m_packets.size() >= m_maxPackets)
    {
        throw StreamFullError{ m_satelliteName, m_maxPackets };
    }
    m_packets.push_back(packet);
}

void DataStream::Print() const
{
    std::cout << "Поток спутника " << m_satelliteName
              << " содержит " << m_packets.size() << " пакетов" << std::endl;
    for (const auto& p : m_packets)
    {
        p.Print();
    }
}
