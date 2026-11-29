#pragma once

#include <cstddef>
#include <stdexcept>
#include <string>
#include <string_view>

// Нарушено правило допустимости данных: в правильной программе до этого дойти не должно.
class InvalidMeasurementError : public std::logic_error
{
public:
    explicit InvalidMeasurementError(std::string_view reason)
        : std::logic_error{ "некорректное измерение: " + std::string(reason) }
    {
    }
};

// Превышена вместимость контейнера предметной области (ошибка времени работы)
class CapacityExceededError : public std::runtime_error
{
public:
    explicit CapacityExceededError(const std::string& message)
        : std::runtime_error{ message }
    {
    }
};

class PacketFullError : public CapacityExceededError
{
public:
    PacketFullError(std::string_view packetId, std::size_t capacity)
        : CapacityExceededError{ "пакет " + std::string(packetId)
                                 + " переполнен (максимум " + std::to_string(capacity) + ")" }
    {
    }
};

class StreamFullError : public CapacityExceededError
{
public:
    StreamFullError(std::string_view satelliteName, std::size_t capacity)
        : CapacityExceededError{ "поток " + std::string(satelliteName)
                                 + " переполнен (максимум " + std::to_string(capacity) + " пакетов)" }
    {
    }
};
