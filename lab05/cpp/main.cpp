#include "AlertCenter.hpp"
#include "AnomalyDetector.hpp"
#include "BaseMeasurement.hpp"
#include "DataStream.hpp"
#include "DomainErrors.hpp"
#include "GroundStation.hpp"
#include "HumidityMeasurement.hpp"
#include "IAlertable.hpp"
#include "Instrument.hpp"
#include "NormPolicies.hpp"
#include "Packet.hpp"
#include "PressureMeasurement.hpp"
#include "TemperatureMeasurement.hpp"

#include <iostream>
#include <limits>
#include <memory>
#include <stdexcept>
#include <string_view>
#include <typeinfo>

namespace
{
std::unique_ptr<Instrument> MakeInstrument(std::string_view name, double accuracy)
{
    return std::make_unique<Instrument>(name, accuracy);
}

// Здесь понятно, что делать с переполнением: измерение уходит в запасной пакет.
// Если переполнен и запасной, исключение летит дальше - решать будет вызывающий код.
void Distribute(const std::shared_ptr<BaseMeasurement>& measurement, Packet& main, Packet& spare)
{
    try
    {
        main.AddMeasurement(measurement);
        std::cout << "  измерение #" << measurement->GetNumber() << " -> пакет " << main.GetId() << std::endl;
    }
    catch (const PacketFullError& error)
    {
        std::cout << "  " << error.what() << ": измерение #" << measurement->GetNumber()
                  << " -> запасной пакет " << spare.GetId() << std::endl;
        spare.AddMeasurement(measurement);
    }
}
}

int main()
{
    std::shared_ptr<GroundStation> station = std::make_shared<GroundStation>("NOAA-GS-1");

    std::cout << "===== 1. Интерфейс IAlertable: код работает через контракт =====" << std::endl;
    AlertCenter center;
    TemperatureMeasurement hot(120.0, 55.75, 37.62, "2026-10-15T10:00", station, MakeInstrument("T-100", 0.5));
    PressureMeasurement calm(1013.2, 55.75, 37.62, "2026-10-15T10:00", station, MakeInstrument("P-200", 0.1));
    std::cout << "-- AlertCenter::Process(const IAlertable&) принимает любой класс-реализацию --" << std::endl;
    center.Process(hot);
    center.Process(calm);

    std::cout << "\n===== 2. Множественное наследование =====" << std::endl;
    const BaseMeasurement& asBase = hot;
    const IAlertable& asAlertable = hot;
    std::cout << "Как BaseMeasurement: " << asBase.Describe() << std::endl;
    std::cout << "Как IAlertable:      " << asAlertable.GetAlertText() << std::endl;

    std::cout << "\n===== 3. Раннее и позднее связывание =====" << std::endl;
    std::unique_ptr<BaseMeasurement> items[3];
    items[0] = std::make_unique<TemperatureMeasurement>(25.5, 55.75, 37.62, "2026-10-15T10:00",
                                                        station, MakeInstrument("T-101", 0.5));
    items[1] = std::make_unique<PressureMeasurement>(1013.2, 55.75, 37.62, "2026-10-15T10:00",
                                                     station, MakeInstrument("P-201", 0.1));
    items[2] = std::make_unique<HumidityMeasurement>(60.0, 55.75, 37.62, "2026-10-15T10:01",
                                                     station, MakeInstrument("H-300", 1.0));
    std::cout << "-- вызов через указатель на BaseMeasurement --" << std::endl;
    for (const std::unique_ptr<BaseMeasurement>& item : items)
    {
        std::cout << "GetKind() (не виртуальный):  " << item->GetKind() << std::endl;
        std::cout << "Describe() (виртуальный):    " << item->Describe() << std::endl;
    }
    std::cout << "-- тот же метод через объект наследника --" << std::endl;
    std::cout << "hot.GetKind(): " << hot.GetKind() << std::endl;

    std::cout << "\n===== 4. dynamic_cast: проверка типа во время выполнения =====" << std::endl;
    for (const std::unique_ptr<BaseMeasurement>& item : items)
    {
        center.TryProcess(*item);
    }
    std::cout << "-- приведение к ссылке при неподходящем типе бросает bad_cast --" << std::endl;
    try
    {
        const IAlertable& impossible = dynamic_cast<const IAlertable&>(*items[2]);
        impossible.NeedsAlert();
    }
    catch (const std::bad_cast&)
    {
        std::cout << "Перехвачено std::bad_cast: влажность не реализует IAlertable" << std::endl;
    }

    std::cout << "\n===== 5. Конфигурирование: объект поведения INormPolicy =====" << std::endl;
    TemperatureMeasurement altitude(20.0, 0.0, 0.0, "2026-10-15T12:00", station, MakeInstrument("T-200", 0.5));
    AnomalyDetector detector(std::make_unique<TroposphereNorm>());
    std::cout << "Норма: " << detector.GetPolicyName() << ", 20 градусов аномалия: "
              << (detector.IsAnomaly(altitude) ? "да" : "нет") << std::endl;
    std::cout << "-- правило заменено во время работы --" << std::endl;
    detector.SetPolicy(std::make_unique<StratosphereNorm>());
    std::cout << "Норма: " << detector.GetPolicyName() << ", 20 градусов аномалия: "
              << (detector.IsAnomaly(altitude) ? "да" : "нет") << std::endl;

    std::cout << "\n===== 6. Исключения =====" << std::endl;
    std::cout << "-- 6.1 некорректное значение: InvalidMeasurementError --" << std::endl;
    const int numbersBefore = BaseMeasurement::GetCreatedCount();
    try
    {
        TemperatureMeasurement fine(10.0, 0.0, 0.0, "2026-10-15T13:00", station, MakeInstrument("T-A", 0.3));
        std::cout << "fine создан, создаём измерение с NaN" << std::endl;
        TemperatureMeasurement broken(std::numeric_limits<double>::quiet_NaN(), 0.0, 0.0,
                                      "2026-10-15T13:01", station, MakeInstrument("T-B", 0.3));
        std::cout << "до этой строки управление не дойдёт" << std::endl;
    }
    catch (const InvalidMeasurementError& error)
    {
        std::cout << "Перехвачено: " << error.what() << std::endl;
    }
    catch (const std::exception& error)
    {
        std::cout << "Неожиданная ошибка: " << error.what() << std::endl;
    }
    std::cout << "Номеров израсходовано: " << (BaseMeasurement::GetCreatedCount() - numbersBefore)
              << " (только на fine, некорректное измерение номер не получило)" << std::endl;

    std::cout << "\n-- 6.2 переполнение пакета: PacketFullError --" << std::endl;
    {
        std::shared_ptr<BaseMeasurement> data[3];
        data[0] = std::make_shared<TemperatureMeasurement>(1.0, 0.0, 0.0, "2026-10-15T14:00", station, MakeInstrument("T-1", 0.5));
        data[1] = std::make_shared<TemperatureMeasurement>(2.0, 0.0, 0.0, "2026-10-15T14:01", station, MakeInstrument("T-2", 0.5));
        data[2] = std::make_shared<TemperatureMeasurement>(3.0, 0.0, 0.0, "2026-10-15T14:02", station, MakeInstrument("T-3", 0.5));

        Packet main("P001", 2);
        Packet spare("P002", 5);
        for (const std::shared_ptr<BaseMeasurement>& measurement : data)
        {
            Distribute(measurement, main, spare);
        }
        std::cout << "В основном пакете: " << main.GetCount() << ", в запасном: " << spare.GetCount() << std::endl;

        std::cout << "\n-- 6.3 пустое измерение и строгая гарантия --" << std::endl;
        std::shared_ptr<BaseMeasurement> empty;
        const std::size_t countBefore = main.GetCount();
        try
        {
            main.AddMeasurement(empty);
        }
        catch (const std::invalid_argument& error)
        {
            std::cout << "Перехвачено: " << error.what() << std::endl;
        }
        std::cout << "Измерений в пакете до и после неудачной попытки: " << countBefore << " и " << main.GetCount() << std::endl;

        std::cout << "\n-- 6.4 переполнение потока: обработчики от частного типа к общему --" << std::endl;
        DataStream stream("NOAA-20", 1);
        stream.AddPacket(main);
        try
        {
            stream.AddPacket(spare);
        }
        catch (const PacketFullError& error)
        {
            std::cout << "Пакет: " << error.what() << std::endl;
        }
        catch (const CapacityExceededError& error)
        {
            std::cout << "Превышена вместимость: " << error.what() << std::endl;
        }
        catch (const std::exception& error)
        {
            std::cout << "Прочая ошибка: " << error.what() << std::endl;
        }
        std::cout << "-- выход из блока --" << std::endl;
    }

    std::cout << "\n===== Конец main =====" << std::endl;
    return 0;
}
