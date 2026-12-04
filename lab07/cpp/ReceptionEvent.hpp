#pragma once

#include <cstddef>
#include <string>
#include <variant>

// Событие приёма данных: ровно одно из трёх, у каждого свои данные
// (сценарии предметной области: успешный приём, некорректный пакет, потеря связи).
struct PacketAccepted
{
    std::string packetId{};
    std::size_t measurementCount{ 0 };
};

struct PacketRejected
{
    std::string packetId{};
    std::string reason{};
};

struct LinkLost
{
    std::string satellite{};
    int lastNumber{ 0 };
};

using ReceptionEvent = std::variant<PacketAccepted, PacketRejected, LinkLost>;
