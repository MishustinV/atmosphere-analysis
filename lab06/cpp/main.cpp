#include "AlertCatalog.hpp"
#include "BaseMeasurement.hpp"
#include "Duration.hpp"
#include "FundSearch.hpp"
#include "GroundStation.hpp"
#include "HumidityMeasurement.hpp"
#include "Instrument.hpp"
#include "PressureMeasurement.hpp"
#include "Statistics.hpp"
#include "TemperatureMeasurement.hpp"

#include <algorithm>
#include <iostream>
#include <memory>
#include <stdexcept>
#include <string_view>
#include <vector>

namespace
{
std::unique_ptr<Instrument> MakeInstrument(std::string_view name, double accuracy)
{
    return std::make_unique<Instrument>(name, accuracy);
}

void PrintFound(const std::shared_ptr<BaseMeasurement>& measurement)
{
    if (measurement)
    {
        std::cout << "  найдено: " << *measurement << std::endl;
    }
    else
    {
        std::cout << "  не найдено" << std::endl;
    }
}
}

int main()
{
    std::cout << std::boolalpha;
    std::shared_ptr<GroundStation> station = std::make_shared<GroundStation>("NOAA-GS-1");

    std::cout << "===== 1. Перегрузка функций: Find =====" << std::endl;
    Storage storage;
    storage.push_back(std::make_shared<TemperatureMeasurement>(25.5, 55.75, 37.62, "2026-10-15T10:00", station, MakeInstrument("T-100", 0.5)));
    storage.push_back(std::make_shared<PressureMeasurement>(1013.2, 55.75, 37.62, "2026-10-15T10:00", station, MakeInstrument("P-200", 0.1)));
    storage.push_back(std::make_shared<HumidityMeasurement>(60.0, 55.75, 37.62, "2026-10-15T10:01", station, MakeInstrument("H-300", 1.0)));
    storage.push_back(std::make_shared<HumidityMeasurement>(120.0, 55.75, 37.62, "2026-10-15T10:02", station, MakeInstrument("H-301", 1.0)));

    std::cout << "-- Find(storage, 2): версия с инвентарным номером --" << std::endl;
    PrintFound(Find(storage, 2));
    std::cout << "-- Find(storage, \"humidity\"): версия с названием параметра --" << std::endl;
    PrintFound(Find(storage, "humidity"));
    std::cout << "-- Find(storage, 99): ничего нет --" << std::endl;
    PrintFound(Find(storage, 99));

    std::cout << "\n===== 2. Перегрузка операторов: Duration =====" << std::endl;
    const Duration interval{ 1, 30 };
    Duration total = interval * 4 + Duration{ 0, 45 };
    std::cout << "interval * 4 + 0:45 = " << total << std::endl;
    total += Duration{ 2 };
    std::cout << "после += 2:00       = " << total << std::endl;
    total *= 2;
    std::cout << "после *= 2          = " << total << std::endl;
    std::cout << "3 * interval        = " << 3 * interval << std::endl;
    std::cout << "interval < total:  " << (interval < total) << std::endl;
    std::cout << "interval >= total: " << (interval >= total) << std::endl;
    std::cout << "interval == 1:30:  " << (interval == Duration{ 1, 30 }) << std::endl;
    std::cout << "interval != total: " << (interval != total) << std::endl;
    // Duration wrong = 10;   // не скомпилируется: конструктор explicit

    std::cout << "\n-- сравнение измерений по содержимому --" << std::endl;
    {
        TemperatureMeasurement first(20.0, 1.0, 2.0, "2026-10-15T09:00", station, MakeInstrument("T-1", 0.5));
        TemperatureMeasurement second(20.0, 1.0, 2.0, "2026-10-15T09:00", station, MakeInstrument("T-2", 0.3));
        PressureMeasurement third(20.0, 1.0, 2.0, "2026-10-15T09:00", station, MakeInstrument("P-1", 0.1));
        std::cout << "first == second (одно содержимое, разные приборы): " << (first == second) << std::endl;
        std::cout << "first != second:                                  " << (first != second) << std::endl;
        std::cout << "first == third (другой тип):                      " << (first == third) << std::endl;
        std::cout << "-- выход из блока --" << std::endl;
    }

    std::cout << "\n===== 3. Вывод в поток: operator<< =====" << std::endl;
    std::cout << "Duration (friend, закрытые секунды): " << interval << std::endl;
    std::cout << "Иерархия через ссылку на BaseMeasurement:" << std::endl;
    for (const std::shared_ptr<BaseMeasurement>& item : storage)
    {
        std::cout << "  " << *item << std::endl;
    }

    std::cout << "\n===== 4. Шаблонные функции с концептом Numeric =====" << std::endl;
    const std::size_t anomalies = static_cast<std::size_t>(std::count_if(storage.begin(), storage.end(),
        [](const std::shared_ptr<BaseMeasurement>& item) { return !item->IsNormal(); }));
    std::cout << "Percent<size_t>: аномальных " << anomalies << " из " << storage.size() << " = "
              << Percent(anomalies, storage.size()) << " %" << std::endl;
    std::cout << "Percent<int>(3, 12)      = " << Percent(3, 12) << std::endl;
    std::cout << "Percent<double>(1.5, 6.0) = " << Percent(1.5, 6.0) << std::endl;
    const std::vector<int> counts{ 3, 5, 10 };
    const std::vector<double> values{ 1.5, 2.5, 5.0 };
    std::cout << "Average<int>:    " << Average(counts) << std::endl;
    std::cout << "Average<double>: " << Average(values) << std::endl;
    try
    {
        std::cout << Percent(1, 0) << std::endl;
    }
    catch (const std::invalid_argument& error)
    {
        std::cout << "Перехвачено: " << error.what() << std::endl;
    }
    // Percent(std::string{ "3" }, std::string{ "12" });  // не скомпилируется: строка не Numeric
    // Percent(Duration{ 3 }, Duration{ 12 });            // не скомпилируется: Duration не Numeric
    // Percent(3, 12.0);                                  // не скомпилируется: T выводится как int и как double

    std::cout << "\n===== 5. Шаблонный класс AlertCatalog<T> =====" << std::endl;
    AlertCatalog<TemperatureMeasurement> temperatures{ "Температура" };
    temperatures.Add(std::make_unique<TemperatureMeasurement>(120.0, 0.0, 0.0, "2026-10-15T11:00", station, MakeInstrument("T-A", 0.5)));
    temperatures.Add(std::make_unique<TemperatureMeasurement>(20.0, 0.0, 0.0, "2026-10-15T11:01", station, MakeInstrument("T-B", 0.5)));

    AlertCatalog<PressureMeasurement> pressures{ "Давление" };
    pressures.Add(std::make_unique<PressureMeasurement>(-5.0, 0.0, 0.0, "2026-10-15T11:02", station, MakeInstrument("P-A", 0.1)));
    pressures.Add(std::make_unique<PressureMeasurement>(1013.2, 0.0, 0.0, "2026-10-15T11:03", station, MakeInstrument("P-B", 0.1)));

    std::cout << "-- обычные методы --" << std::endl;
    std::cout << temperatures.GetName() << ": тревог " << temperatures.CountAlerts() << " из " << temperatures.Size() << std::endl;
    std::cout << pressures.GetName() << ": тревог " << pressures.CountAlerts() << " из " << pressures.Size() << std::endl;
    std::cout << "temperatures[0] - точный тип TemperatureMeasurement, без dynamic_cast: "
              << temperatures[0].GetKind() << ", " << temperatures[0].Describe() << std::endl;

    std::cout << "-- шаблонный метод TakeAll<U> --" << std::endl;
    AlertCatalog<IAlertable> all{ "Все источники тревог" };
    all.TakeAll(temperatures);
    all.TakeAll(pressures);
    std::cout << all.GetName() << ": " << all.Size() << " (в temperatures: " << temperatures.Size()
              << ", в pressures: " << pressures.Size() << ")" << std::endl;

    std::cout << "-- шаблонный метод ForEach<Visitor> --" << std::endl;
    all.ForEach([](const IAlertable& item)
    {
        if (item.NeedsAlert())
        {
            std::cout << "  ТРЕВОГА: " << item.GetAlertText() << std::endl;
        }
        else
        {
            std::cout << "  в норме" << std::endl;
        }
    });
    // AlertCatalog<HumidityMeasurement> bad{ "Влажность" };  // не скомпилируется: нет IAlertable
    // temperatures.TakeAll(all);                             // не скомпилируется: IAlertable не наследник TemperatureMeasurement

    std::cout << "\n===== Конец main =====" << std::endl;
    return 0;
}
