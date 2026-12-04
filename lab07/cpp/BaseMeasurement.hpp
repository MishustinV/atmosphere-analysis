#pragma once

#include "GroundStation.hpp"
#include "Instrument.hpp"

#include <iosfwd>
#include <memory>
#include <string>
#include <string_view>

// Абстрактный базовый класс: одно измерение параметра атмосферы.
// Что именно измерено и что считать нормой, знают только наследники.
class BaseMeasurement
{
private:
    // Общий счётчик на все измерения (статическое поле)
    inline static int m_lastNumber{ 0 };

    // Проверка правила предметной области: значение не NaN и не бесконечность
    static double CheckValue(double value);

    double m_value{ 0.0 };
    int m_number{ 0 };
    double m_latitude{ 0.0 };
    double m_longitude{ 0.0 };
    std::string m_timestamp{};
    // Станция общая для многих измерений: копии делят её (поверхностное копирование)
    std::shared_ptr<GroundStation> m_station{};
    // Прибор у каждого измерения свой: копия получает собственный экземпляр (глубокое копирование)
    std::unique_ptr<Instrument> m_instrument{};

public:
    virtual ~BaseMeasurement() noexcept;

    // Статические члены
    static int NextNumber();
    static int GetCreatedCount();

    // Чисто виртуальные методы: у каждого наследника своя реализация
    virtual bool IsNormal() const = 0;
    virtual std::string GetParameter() const = 0;
    virtual std::string GetUnit() const = 0;
    virtual std::unique_ptr<BaseMeasurement> Clone() const = 0;

    // Есть реализация; наследник может её дополнить или заменить
    virtual std::string Describe() const;

    // Невиртуальный метод: версия выбирается при компиляции по типу ссылки (раннее связывание)
    std::string GetKind() const;

    int GetNumber() const
    {
        return m_number;
    }

    double GetValue() const
    {
        return m_value;
    }

    double GetLatitude() const
    {
        return m_latitude;
    }

    double GetLongitude() const
    {
        return m_longitude;
    }

    const std::string& GetTimestamp() const
    {
        return m_timestamp;
    }

    std::string GetStationCode() const;
    std::string GetInstrumentName() const;
    double GetInstrumentAccuracy() const;

    // Дата и время из метки вида 2026-10-15T10:00 (find, substr)
    std::string GetDate() const;
    std::string GetTime() const;

    // Меняют общую станцию: изменение видят все измерения этой станции
    void RenameStation(std::string_view code);
    // Меняют собственный прибор измерения
    void CalibrateInstrument(double accuracy);

    // Передача текущего объекта другому объекту (this)
    void SendTo(const GroundStation& station) const;

protected:
    // Конструкторы и присваивание защищены: создать или присвоить базовую часть
    // снаружи нельзя (нет срезки), пользоваться ими могут только наследники.
    BaseMeasurement();
    BaseMeasurement(double value, double latitude, double longitude,
                    std::string_view timestamp,
                    std::shared_ptr<GroundStation> station,
                    std::unique_ptr<Instrument> instrument);
    BaseMeasurement(const BaseMeasurement& other);
    BaseMeasurement(BaseMeasurement&& other) noexcept;
    BaseMeasurement& operator=(const BaseMeasurement& other);
    BaseMeasurement& operator=(BaseMeasurement&& other) noexcept;

    // Общая часть описания: нужна наследникам, остальному коду не нужна
    std::string Header() const;
    static std::string FormatNumber(double value);
};

// Сравнение по содержимому: одинаковый тип, время, координаты и значение.
// != компилятор (C++20) выводит из ==.
bool operator==(const BaseMeasurement& left, const BaseMeasurement& right);

// Вывод для всей иерархии: оператор статический (выбирается по типу ссылки),
// а описание берётся у настоящего типа объекта через виртуальный Describe().
std::ostream& operator<<(std::ostream& out, const BaseMeasurement& measurement);
