#include "BaseMeasurement.hpp"
#include "FunctionDetector.hpp"
#include "GroundStation.hpp"
#include "HumidityMeasurement.hpp"
#include "Instrument.hpp"
#include "MeasurementRecord.hpp"
#include "MeasurementRegistry.hpp"
#include "Overloaded.hpp"
#include "PressureMeasurement.hpp"
#include "ReceptionEvent.hpp"
#include "TemperatureMeasurement.hpp"
#include "Totals.hpp"

#include <algorithm>
#include <array>
#include <iostream>
#include <iterator>
#include <list>
#include <map>
#include <memory>
#include <ranges>
#include <span>
#include <string>
#include <string_view>
#include <variant>
#include <vector>

namespace
{
constexpr std::array<std::string_view, 3> PARAMETERS{ "temperature", "pressure", "humidity" };
const std::array<double, 3> CORRECTIONS{ 0.5, -0.2, 0.1 };

std::unique_ptr<Instrument> MakeInstrument(std::string_view name, double accuracy)
{
    return std::make_unique<Instrument>(name, accuracy);
}
}

int main()
{
    std::shared_ptr<GroundStation> station = std::make_shared<GroundStation>("NOAA-GS-1");
    std::shared_ptr<GroundStation> other = std::make_shared<GroundStation>("ESA-GS-2");

    std::cout << "===== 0. Создание измерений (разные классы иерархии) =====" << std::endl;
    MeasurementRegistry registry{ "NOAA-GS-1" };
    registry.Add(std::make_unique<TemperatureMeasurement>(25.5, 55.75, 37.62, "2026-10-15T10:00", station, MakeInstrument("T-100", 0.5)));
    registry.Add(std::make_unique<PressureMeasurement>(1013.2, 55.75, 37.62, "2026-10-15T10:00", station, MakeInstrument("P-200", 0.1)));
    registry.Add(std::make_unique<HumidityMeasurement>(60.0, 55.75, 37.62, "2026-10-15T10:01", station, MakeInstrument("H-300", 1.0)));
    registry.Add(std::make_unique<HumidityMeasurement>(120.0, 55.75, 37.62, "2026-10-15T10:02", station, MakeInstrument("H-301", 1.0)));
    registry.Add(std::make_unique<TemperatureMeasurement>(120.0, 55.75, 37.62, "2026-10-15T10:03", station, MakeInstrument("T-101", 0.5)));
    registry.Add(std::make_unique<TemperatureMeasurement>(18.0, 55.75, 37.62, "2026-10-15T09:30", station, MakeInstrument("T-102", 0.5)));
    registry.Add(std::make_unique<TemperatureMeasurement>(-5.0, 48.85, 2.35, "2026-10-15T09:45", other, MakeInstrument("T-900", 0.5)));

    std::cout << "\n===== 1. Контейнеры =====" << std::endl;
    std::cout << "-- vector<unique_ptr<BaseMeasurement>>: объекты разных классов через указатель на базу --" << std::endl;
    for (const std::unique_ptr<BaseMeasurement>& item : registry.GetItems())
    {
        std::cout << "  " << *item << std::endl;
    }

    std::cout << "-- array<string_view, 3>: фиксированный набор параметров --" << std::endl;
    std::cout << "  размер " << PARAMETERS.size() << ", PARAMETERS[1] = " << PARAMETERS[1] << std::endl;

    std::cout << "-- list<string>: очередь пакетов на разбор --" << std::endl;
    std::list<std::string> queue{ "P001", "P002", "P003", "P004" };

    std::cout << "-- map<string, int>: сколько измерений каждого параметра (обход по алфавиту) --" << std::endl;
    std::map<std::string, int> countByParameter;
    std::ranges::for_each(registry.GetItems(), [&countByParameter](const std::unique_ptr<BaseMeasurement>& item) {
        ++countByParameter[item->GetParameter()];
    });
    for (const auto& [parameter, count] : countByParameter)
    {
        std::cout << "  " << parameter << ": " << count << std::endl;
    }

    std::cout << "-- span<const double>: одна функция для вектора, массива и части вектора --" << std::endl;
    const std::vector<double> sample{ 25.5, 18.0, -5.0, 120.0 };
    std::cout << "  SumOf(vector)            = " << SumOf(sample) << std::endl;
    std::cout << "  SumOf(первые два)        = " << SumOf(std::span{ sample }.first(2)) << std::endl;
    std::cout << "  SumOf(array поправок)    = " << SumOf(CORRECTIONS) << std::endl;

    std::cout << "\n===== 2. Алгоритмы и лямбда-функции =====" << std::endl;
    std::cout << "-- sort: измерения по времени (метод реестра) --" << std::endl;
    registry.SortByTime();
    for (const std::unique_ptr<BaseMeasurement>& item : registry.GetItems())
    {
        std::cout << "  " << item->GetTimestamp() << " #" << item->GetNumber() << " " << item->GetParameter() << std::endl;
    }

    std::cout << "-- find_if: первое аномальное измерение --" << std::endl;
    const auto firstAnomaly = std::ranges::find_if(registry.GetItems(), [](const std::unique_ptr<BaseMeasurement>& item) {
        return !item->IsNormal();
    });
    if (firstAnomaly != registry.GetItems().end())
    {
        std::cout << "  найдено: " << **firstAnomaly << std::endl;
    }

    std::cout << "-- find и erase для list: пакет P003 вышел из очереди --" << std::endl;
    const auto position = std::ranges::find(queue, std::string{ "P003" });
    if (position != queue.end())
    {
        queue.erase(position);
    }
    std::erase(queue, "P001");
    std::cout << "  в очереди осталось: " << queue.size() << std::endl;

    std::cout << "-- transform: измерения -> записи --" << std::endl;
    std::vector<MeasurementRecord> records = registry.ToRecords();
    std::cout << "  записей: " << records.size() << std::endl;

    std::cout << "-- copy_if: аномальные записи; copy: полная копия --" << std::endl;
    std::vector<MeasurementRecord> anomalies;
    std::ranges::copy_if(records, std::back_inserter(anomalies), [](const MeasurementRecord& record) {
        return !record.normal;
    });
    std::vector<MeasurementRecord> archive;
    std::ranges::copy(records, std::back_inserter(archive));
    std::cout << "  аномалий: " << anomalies.size() << ", в архиве: " << archive.size() << std::endl;

    std::cout << "-- any_of: есть ли аномальная температура --" << std::endl;
    const bool hotTemperature = std::ranges::any_of(anomalies, [](const MeasurementRecord& record) {
        return record.parameter == "temperature";
    });
    std::cout << "  " << (hotTemperature ? "да" : "нет") << std::endl;

    std::cout << "-- min_element и max_element: температура (проекция по полю value) --" << std::endl;
    std::vector<MeasurementRecord> temperatures;
    std::ranges::copy_if(records, std::back_inserter(temperatures), [](const MeasurementRecord& record) {
        return record.parameter == "temperature";
    });
    const auto coldest = std::ranges::min_element(temperatures, {}, &MeasurementRecord::value);
    const auto warmest = std::ranges::max_element(temperatures, {}, &MeasurementRecord::value);
    std::cout << "  минимум: " << *coldest << std::endl;
    std::cout << "  максимум: " << *warmest << std::endl;

    std::cout << "-- views::filter | views::transform: параметры аномальных записей (без копирования) --" << std::endl;
    auto anomalyNames = records
                      | std::views::filter([](const MeasurementRecord& record) { return !record.normal; })
                      | std::views::transform([](const MeasurementRecord& record) { return record.parameter; });
    for (const std::string& name : anomalyNames)
    {
        std::cout << "  " << name << std::endl;
    }

    std::cout << "-- remove_if + erase и std::erase_if: убрать нормальные записи из архива --" << std::endl;
    const auto removedTail = std::ranges::remove_if(archive, [](const MeasurementRecord& record) { return record.normal; });
    archive.erase(removedTail.begin(), removedTail.end());
    std::cout << "  в архиве осталось: " << archive.size() << std::endl;
    std::erase_if(temperatures, [](const MeasurementRecord& record) { return record.value > 100.0; });
    std::cout << "  температур после erase_if: " << temperatures.size() << std::endl;

    std::cout << "-- transform: значения температур в вектор double --" << std::endl;
    std::vector<double> temperatureValues;
    std::ranges::transform(temperatures, std::back_inserter(temperatureValues), [](const MeasurementRecord& record) {
        return record.value;
    });
    std::cout << "  сумма: " << SumOf(temperatureValues) << std::endl;

    std::cout << "-- erase_if для реестра: аномальные измерения удаляются и уничтожаются --" << std::endl;
    registry.RemoveAnomalies();
    std::cout << "  в реестре осталось: " << registry.GetItems().size() << std::endl;

    std::cout << "\n===== 3. std::variant и std::visit =====" << std::endl;
    const std::vector<ReceptionEvent> events{
        PacketAccepted{ "P001", 10 },
        PacketRejected{ "P002", "нет части полей" },
        LinkLost{ "NOAA-20", 6 },
        PacketAccepted{ "P004", 4 },
    };
    for (const ReceptionEvent& event : events)
    {
        std::visit(Overloaded{
            [](const PacketAccepted& accepted) {
                std::cout << "  принят пакет " << accepted.packetId << ", измерений: " << accepted.measurementCount << std::endl;
            },
            [](const PacketRejected& rejected) {
                std::cout << "  отклонён пакет " << rejected.packetId << ": " << rejected.reason << std::endl;
            },
            [](const LinkLost& lost) {
                std::cout << "  потеряна связь со спутником " << lost.satellite << ", последнее измерение #" << lost.lastNumber << std::endl;
            },
        }, event);
    }
    const auto packetsWithId = std::ranges::count_if(events, [](const ReceptionEvent& event) {
        return std::visit([](const auto& concrete) { return requires { concrete.packetId; }; }, event);
    });
    const auto lostCount = std::ranges::count_if(events, [](const ReceptionEvent& event) {
        return std::holds_alternative<LinkLost>(event);
    });
    std::cout << "  событий с пакетом: " << packetsWithId << ", потерь связи: " << lostCount << std::endl;

    std::cout << "\n===== 4. Захват переменных =====" << std::endl;
    double limit = 50.0;
    const auto byValue = [limit](const MeasurementRecord& record) { return record.value > limit; };
    const auto byReference = [&limit](const MeasurementRecord& record) { return record.value > limit; };
    limit = 1000.0;
    std::cout << "limit изменён на " << limit << " после создания лямбд" << std::endl;
    std::cout << "[limit]  (копия, 50):     значений больше: " << std::ranges::count_if(records, byValue) << std::endl;
    std::cout << "[&limit] (ссылка, 1000):  значений больше: " << std::ranges::count_if(records, byReference) << std::endl;
    std::cout << "[this] в методе реестра: измерений станции NOAA-GS-1: " << registry.CountFromStation() << std::endl;

    std::cout << "\n===== 5. std::function в поле =====" << std::endl;
    TemperatureMeasurement altitude(20.0, 0.0, 0.0, "2026-10-15T12:00", station, MakeInstrument("T-200", 0.5));
    FunctionDetector detector{ [](double value) { return value < -90.0 || value > 60.0; } };
    std::cout << "правило тропосферы, 20 градусов - аномалия: " << (detector.IsAnomaly(altitude) ? "да" : "нет") << std::endl;
    detector.SetRule([](double value) { return value < -80.0 || value > 0.0; });
    std::cout << "правило стратосферы, 20 градусов - аномалия: " << (detector.IsAnomaly(altitude) ? "да" : "нет") << std::endl;
    const double upper = 30.0;
    detector.SetRule([upper](double value) { return value > upper; });
    std::cout << "правило с захватом [upper = 30], 20 градусов - аномалия: " << (detector.IsAnomaly(altitude) ? "да" : "нет") << std::endl;

    std::cout << "\n===== 6. Обобщённая лямбда =====" << std::endl;
    const auto printAll = [](const auto& container) {
        for (const auto& element : container)
        {
            std::cout << element << "; ";
        }
        std::cout << std::endl;
    };
    std::cout << "array<string_view>:      ";
    printAll(PARAMETERS);
    std::cout << "list<string>:            ";
    printAll(queue);
    std::cout << "vector<double>:          ";
    printAll(temperatureValues);
    std::cout << "vector<MeasurementRecord>: ";
    printAll(anomalies);
    const auto printVector = []<typename T>(const std::vector<T>& values) {
        std::cout << "шаблонная лямбда, элементов " << values.size() << ": ";
        for (const T& value : values)
        {
            std::cout << value << "; ";
        }
        std::cout << std::endl;
    };
    printVector(sample);
    // printVector(queue);   // не скомпилируется: list не vector

    std::cout << "\n===== Конец main =====" << std::endl;
    return 0;
}
