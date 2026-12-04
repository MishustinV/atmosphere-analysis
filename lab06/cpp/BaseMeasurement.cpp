#include "BaseMeasurement.hpp"
#include "DomainErrors.hpp"

#include <cmath>
#include <iostream>
#include <typeinfo>
#include <sstream>
#include <utility>

BaseMeasurement::BaseMeasurement()
    : BaseMeasurement{ 0.0, 0.0, 0.0, "1970-01-01T00:00",
                       std::make_shared<GroundStation>("unknown"),
                       std::make_unique<Instrument>("unknown", 0.0) }
{
}

BaseMeasurement::BaseMeasurement(double value, double latitude, double longitude,
                                 std::string_view timestamp,
                                 std::shared_ptr<GroundStation> station,
                                 std::unique_ptr<Instrument> instrument)
    : m_value{ CheckValue(value) }
    , m_number{ NextNumber() }
    , m_latitude{ latitude }
    , m_longitude{ longitude }
    , m_timestamp{ timestamp }
    , m_station{ std::move(station) }
    , m_instrument{ std::move(instrument) }
{
    std::cout << "BaseMeasurement(): #" << m_number << std::endl;
}

// Копирование: новый объект получает новый номер,
// станция общая (поверхностно), прибор свой (глубоко).
BaseMeasurement::BaseMeasurement(const BaseMeasurement& other)
    : m_value{ other.m_value }
    , m_number{ NextNumber() }
    , m_latitude{ other.m_latitude }
    , m_longitude{ other.m_longitude }
    , m_timestamp{ other.m_timestamp }
    , m_station{ other.m_station }
    , m_instrument{ other.m_instrument ? std::make_unique<Instrument>(*other.m_instrument) : nullptr }
{
    std::cout << "BaseMeasurement(копия): #" << m_number << " <- #" << other.m_number << std::endl;
}

// Перемещение: данные забираются, номер переходит к новому объекту.
BaseMeasurement::BaseMeasurement(BaseMeasurement&& other) noexcept
    : m_value{ other.m_value }
    , m_number{ other.m_number }
    , m_latitude{ other.m_latitude }
    , m_longitude{ other.m_longitude }
    , m_timestamp{ std::move(other.m_timestamp) }
    , m_station{ std::move(other.m_station) }
    , m_instrument{ std::move(other.m_instrument) }
{
    other.m_number = 0;
    std::cout << "BaseMeasurement(перемещение): #" << m_number << std::endl;
}

BaseMeasurement& BaseMeasurement::operator=(const BaseMeasurement& other)
{
    if (this == &other)
    {
        std::cout << "BaseMeasurement::operator=: самоприсваивание, ничего не делаем" << std::endl;
        return *this;
    }
    // Номер не меняется: у объекта своя личность
    m_value = other.m_value;
    m_latitude = other.m_latitude;
    m_longitude = other.m_longitude;
    m_timestamp = other.m_timestamp;
    m_station = other.m_station;
    m_instrument = other.m_instrument ? std::make_unique<Instrument>(*other.m_instrument) : nullptr;
    std::cout << "BaseMeasurement::operator=(копия): #" << m_number << " <- #" << other.m_number << std::endl;
    return *this;
}

BaseMeasurement& BaseMeasurement::operator=(BaseMeasurement&& other) noexcept
{
    if (this == &other)
    {
        return *this;
    }
    m_value = other.m_value;
    m_latitude = other.m_latitude;
    m_longitude = other.m_longitude;
    m_timestamp = std::move(other.m_timestamp);
    m_station = std::move(other.m_station);
    m_instrument = std::move(other.m_instrument);
    std::cout << "BaseMeasurement::operator=(перемещение): #" << m_number << " <- #" << other.m_number << std::endl;
    return *this;
}

// Здесь нельзя вызывать виртуальные методы: к этому моменту наследника уже нет.
BaseMeasurement::~BaseMeasurement() noexcept
{
    std::cout << "~BaseMeasurement: #" << m_number << std::endl;
}

double BaseMeasurement::CheckValue(double value)
{
    if (std::isnan(value) || std::isinf(value))
    {
        throw InvalidMeasurementError{ "значение не может быть NaN или бесконечностью" };
    }
    return value;
}

std::string BaseMeasurement::GetKind() const
{
    return "измерение";
}

int BaseMeasurement::NextNumber()
{
    return ++m_lastNumber;
}

int BaseMeasurement::GetCreatedCount()
{
    return m_lastNumber;
}

std::string BaseMeasurement::GetStationCode() const
{
    return m_station ? m_station->GetCode() : std::string{ "не задана" };
}

std::string BaseMeasurement::GetInstrumentName() const
{
    return m_instrument ? m_instrument->GetName() : std::string{ "не задан" };
}

double BaseMeasurement::GetInstrumentAccuracy() const
{
    return m_instrument ? m_instrument->GetAccuracy() : 0.0;
}

std::string BaseMeasurement::GetDate() const
{
    const std::size_t pos = m_timestamp.find('T');
    return pos == std::string::npos ? m_timestamp : m_timestamp.substr(0, pos);
}

std::string BaseMeasurement::GetTime() const
{
    const std::size_t pos = m_timestamp.find('T');
    return pos == std::string::npos ? std::string{} : m_timestamp.substr(pos + 1);
}

void BaseMeasurement::RenameStation(std::string_view code)
{
    if (m_station)
    {
        m_station->Rename(code);
    }
}

void BaseMeasurement::CalibrateInstrument(double accuracy)
{
    if (m_instrument)
    {
        m_instrument->Calibrate(accuracy);
    }
}

void BaseMeasurement::SendTo(const GroundStation& station) const
{
    station.Receive(*this);
}

std::string BaseMeasurement::Describe() const
{
    return Header() + " [станция " + GetStationCode() + ", прибор " + GetInstrumentName()
           + "], " + (IsNormal() ? "норма" : "аномалия");
}

std::string BaseMeasurement::Header() const
{
    return "#" + std::to_string(m_number) + " " + GetParameter() + " = "
           + FormatNumber(m_value) + " " + GetUnit();
}

std::string BaseMeasurement::FormatNumber(double value)
{
    std::ostringstream stream;
    stream << value;
    return stream.str();
}

bool operator==(const BaseMeasurement& left, const BaseMeasurement& right)
{
    return typeid(left) == typeid(right)
           && left.GetTimestamp() == right.GetTimestamp()
           && left.GetLatitude() == right.GetLatitude()
           && left.GetLongitude() == right.GetLongitude()
           && left.GetValue() == right.GetValue();
}

std::ostream& operator<<(std::ostream& out, const BaseMeasurement& measurement)
{
    return out << measurement.Describe();
}
