#include "BaseMeasurement.hpp"
#include "DataStream.hpp"
#include "GroundStation.hpp"
#include "HumidityMeasurement.hpp"
#include "Instrument.hpp"
#include "Packet.hpp"
#include "PressureMeasurement.hpp"
#include "TemperatureMeasurement.hpp"

#include <iostream>
#include <memory>
#include <utility>

int main()
{
    std::shared_ptr<GroundStation> station = std::make_shared<GroundStation>("NOAA-GS-1");

    std::cout << "===== 1. Конструкторы и порядок вызова =====" << std::endl;
    {
        std::cout << "-- по умолчанию --" << std::endl;
        TemperatureMeasurement byDefault;

        std::cout << "-- с параметрами (базовый конструктор вызван в списке инициализации) --" << std::endl;
        TemperatureMeasurement temperature(25.5, 55.75, 37.62, "2026-10-15T10:00",
                                           station, std::make_unique<Instrument>("T-100", 0.5));

        std::cout << "-- выход из блока: деструкторы в обратном порядке --" << std::endl;
    }

    std::cout << "\n===== 2. Массив unique_ptr<BaseMeasurement> разных наследников =====" << std::endl;
    std::unique_ptr<BaseMeasurement> items[3];
    items[0] = std::make_unique<TemperatureMeasurement>(25.5, 55.75, 37.62, "2026-10-15T10:00",
                                                        station, std::make_unique<Instrument>("T-100", 0.5));
    items[1] = std::make_unique<PressureMeasurement>(1013.2, 55.75, 37.62, "2026-10-15T10:00",
                                                     station, std::make_unique<Instrument>("P-200", 0.1));
    items[2] = std::make_unique<HumidityMeasurement>(120.0, 55.75, 37.62, "2026-10-15T10:01",
                                                     station, std::make_unique<Instrument>("H-300", 1.0));

    std::cout << "\n-- работа через указатель на базовый класс --" << std::endl;
    for (const std::unique_ptr<BaseMeasurement>& item : items)
    {
        std::cout << item->Describe() << std::endl;
    }

    std::cout << "\n===== 3. Виртуальный деструктор: уничтожение через указатель на базу =====" << std::endl;
    items[2].reset();

    std::cout << "\n===== 4. Перемещение =====" << std::endl;
    {
        TemperatureMeasurement source(20.0, 0.0, 0.0, "2026-10-15T11:00",
                                      station, std::make_unique<Instrument>("T-101", 0.5));
        TemperatureMeasurement moved = std::move(source);
        std::cout << "moved:  " << moved.Describe() << std::endl;
        std::cout << "source: " << source.Describe() << std::endl;
        std::cout << "-- выход из блока --" << std::endl;
    }

    std::cout << "\n===== 5. Поверхностное и глубокое копирование =====" << std::endl;
    {
        std::shared_ptr<GroundStation> copyStation = std::make_shared<GroundStation>("NOAA-GS-2");
        TemperatureMeasurement original(18.0, 0.0, 0.0, "2026-10-15T12:00",
                                        copyStation, std::make_unique<Instrument>("T-200", 0.5));
        std::cout << "copyStation.use_count() до копирования: " << copyStation.use_count() << std::endl;

        TemperatureMeasurement copy = original;
        std::cout << "copyStation.use_count() после копирования: " << copyStation.use_count() << std::endl;

        std::cout << "\n-- станция (shared_ptr): копия делит её с оригиналом --" << std::endl;
        copy.RenameStation("MOSCOW-GS-7");
        std::cout << "оригинал: " << original.GetStationCode() << std::endl;
        std::cout << "копия:    " << copy.GetStationCode() << std::endl;

        std::cout << "\n-- прибор (unique_ptr): у копии свой экземпляр --" << std::endl;
        copy.CalibrateInstrument(0.1);
        std::cout << "точность прибора оригинала: " << original.GetInstrumentAccuracy() << std::endl;
        std::cout << "точность прибора копии:     " << copy.GetInstrumentAccuracy() << std::endl;
        std::cout << "-- выход из блока --" << std::endl;
    }

    std::cout << "\n===== 6. Clone() через указатель на базовый класс =====" << std::endl;
    std::unique_ptr<BaseMeasurement> twin = items[1]->Clone();
    twin->CalibrateInstrument(0.01);
    std::cout << "оригинал: " << items[1]->Describe() << ", точность " << items[1]->GetInstrumentAccuracy() << std::endl;
    std::cout << "копия:    " << twin->Describe() << ", точность " << twin->GetInstrumentAccuracy() << std::endl;

    std::cout << "\n===== 7. Присваивание и this =====" << std::endl;
    {
        TemperatureMeasurement a(10.0, 0.0, 0.0, "2026-10-15T13:00", station, std::make_unique<Instrument>("T-A", 0.3));
        TemperatureMeasurement b(11.0, 0.0, 0.0, "2026-10-15T13:01", station, std::make_unique<Instrument>("T-B", 0.4));
        TemperatureMeasurement c(12.0, 0.0, 0.0, "2026-10-15T13:02", station, std::make_unique<Instrument>("T-C", 0.5));

        std::cout << "-- цепочка a = b = c (operator= возвращает *this) --" << std::endl;
        a = b = c;
        std::cout << "a: " << a.Describe() << std::endl;

        std::cout << "-- самоприсваивание --" << std::endl;
        TemperatureMeasurement& alias = a;
        a = alias;

        std::cout << "-- передача текущего объекта другому объекту (this) --" << std::endl;
        a.SendTo(*station);
        std::cout << "-- выход из блока --" << std::endl;
    }

    std::cout << "\n===== 8. Строки =====" << std::endl;
    {
        const BaseMeasurement& first = *items[0];
        std::string label = first.GetStationCode() + ": " + first.GetParameter() + " за " + first.GetDate();
        label += " в " + first.GetTime();
        std::cout << "Конкатенация: " << label << std::endl;
        std::cout << "Дата: " << first.GetDate() << ", время: " << first.GetTime() << std::endl;
        std::cout << "Станция содержит \"NOAA\": " << (station->Contains("NOAA") ? "да" : "нет") << std::endl;
        std::cout << "Станция содержит \"ESA\":  " << (station->Contains("ESA") ? "да" : "нет") << std::endl;
        std::cout << "temperature == temperature: " << (first.GetParameter() == "temperature") << std::endl;
        std::cout << "temperature == pressure:    " << (first.GetParameter() == items[1]->GetParameter()) << std::endl;
    }

    std::cout << "\n===== 9. Статические члены =====" << std::endl;
    std::cout << "Создано номеров измерений: " << BaseMeasurement::GetCreatedCount() << std::endl;
    {
        TemperatureMeasurement extra(5.0, 0.0, 0.0, "2026-10-15T14:00", station, std::make_unique<Instrument>("T-X", 0.5));
        std::cout << "Новое измерение получило номер #" << extra.GetNumber()
                  << ", всего номеров: " << BaseMeasurement::GetCreatedCount() << std::endl;
    }

    std::cout << "\n===== 10. Иерархия в пакете (продолжение ЛР 3) =====" << std::endl;
    {
        std::shared_ptr<BaseMeasurement> shared = std::make_shared<PressureMeasurement>(
            1000.0, 0.0, 0.0, "2026-10-15T15:00", station, std::make_unique<Instrument>("P-201", 0.1));
        Packet packet("P001", 5);
        packet.AddMeasurement(shared);
        packet.Print();
        std::cout << "-- выход из блока --" << std::endl;
    }

    std::cout << "\n===== Конец main =====" << std::endl;
    return 0;
}
