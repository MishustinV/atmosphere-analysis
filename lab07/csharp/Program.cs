using System;
using System.Collections.Generic;
using System.Globalization;
using System.Linq;
using System.Text;

namespace Atmosphere;

internal static class Program
{
    private static readonly string[] Parameters = { "temperature", "pressure", "humidity" };
    private static readonly double[] Corrections = { 0.5, -0.2, 0.1 };

    private static void Main()
    {
        Console.OutputEncoding = Encoding.UTF8;
        CultureInfo.CurrentCulture = CultureInfo.InvariantCulture;

        var station = new GroundStation("NOAA-GS-1");
        var other = new GroundStation("ESA-GS-2");

        var registry = new MeasurementRegistry("NOAA-GS-1");
        registry.Add(new TemperatureMeasurement(25.5, 55.75, 37.62, "2026-10-15T10:00", station, NewInstrument("T-100", 0.5)));
        registry.Add(new PressureMeasurement(1013.2, 55.75, 37.62, "2026-10-15T10:00", station, NewInstrument("P-200", 0.1)));
        registry.Add(new HumidityMeasurement(60.0, 55.75, 37.62, "2026-10-15T10:01", station, NewInstrument("H-300", 1.0)));
        registry.Add(new HumidityMeasurement(120.0, 55.75, 37.62, "2026-10-15T10:02", station, NewInstrument("H-301", 1.0)));
        registry.Add(new TemperatureMeasurement(120.0, 55.75, 37.62, "2026-10-15T10:03", station, NewInstrument("T-101", 0.5)));
        registry.Add(new TemperatureMeasurement(18.0, 55.75, 37.62, "2026-10-15T09:30", station, NewInstrument("T-102", 0.5)));
        registry.Add(new TemperatureMeasurement(-5.0, 48.85, 2.35, "2026-10-15T09:45", other, NewInstrument("T-900", 0.5)));

        DemoContainers(registry);
        List<MeasurementRecord> anomalies = DemoAlgorithms(registry, out List<double> temperatureValues);
        DemoVariant();
        DemoCapture(registry);
        DemoFunctionField(station);
        DemoGenericMethod(anomalies, temperatureValues);
    }

    private static Instrument NewInstrument(string name, double accuracy) => new(name, accuracy);

    private static void DemoContainers(MeasurementRegistry registry)
    {
        Console.WriteLine("===== 1. Коллекции =====");
        Console.WriteLine("-- List<BaseMeasurement>: объекты разных классов лежат как ссылки на базовый класс --");
        foreach (BaseMeasurement item in registry.Items)
        {
            Console.WriteLine($"  {item}");
        }

        Console.WriteLine("-- string[]: фиксированный набор параметров --");
        Console.WriteLine($"  размер {Parameters.Length}, Parameters[1] = {Parameters[1]}");

        Console.WriteLine("-- LinkedList<string>: очередь пакетов на разбор --");
        var queue = new LinkedList<string>(new[] { "P001", "P002", "P003", "P004" });
        queue.Remove("P003");
        queue.Remove("P001");
        Console.WriteLine($"  в очереди осталось: {queue.Count}");

        Console.WriteLine("-- SortedDictionary<string, int>: сколько измерений каждого параметра (по алфавиту) --");
        var countByParameter = new SortedDictionary<string, int>();
        foreach (BaseMeasurement item in registry.Items)
        {
            countByParameter.TryGetValue(item.Parameter, out int current);
            countByParameter[item.Parameter] = current + 1;
        }
        foreach ((string parameter, int count) in countByParameter)
        {
            Console.WriteLine($"  {parameter}: {count}");
        }

        Console.WriteLine("-- ReadOnlySpan<double>: одна функция для массива и его части --");
        double[] sample = { 25.5, 18.0, -5.0, 120.0 };
        Console.WriteLine($"  SumOf(массив)          = {Totals.SumOf(sample)}");
        Console.WriteLine($"  SumOf(первые два)      = {Totals.SumOf(sample.AsSpan(0, 2))}");
        Console.WriteLine($"  SumOf(массив поправок) = {Totals.SumOf(Corrections)}");
    }

    private static List<MeasurementRecord> DemoAlgorithms(MeasurementRegistry registry, out List<double> temperatureValues)
    {
        Console.WriteLine("\n===== 2. Алгоритмы: методы коллекций и LINQ =====");
        Console.WriteLine("-- List.Sort с лямбдой: измерения по времени --");
        registry.SortByTime();
        foreach (BaseMeasurement item in registry.Items)
        {
            Console.WriteLine($"  {item.Timestamp} #{item.Number} {item.Parameter}");
        }

        Console.WriteLine("-- FirstOrDefault: первое аномальное измерение --");
        BaseMeasurement? firstAnomaly = registry.Items.FirstOrDefault(item => !item.IsNormal);
        Console.WriteLine(firstAnomaly is null ? "  не найдено" : $"  найдено: {firstAnomaly}");

        Console.WriteLine("-- Select: измерения -> записи --");
        List<MeasurementRecord> records = registry.ToRecords();
        Console.WriteLine($"  записей: {records.Count}");

        Console.WriteLine("-- Where(...).ToList(): аномальные записи; ToList(): полная копия --");
        List<MeasurementRecord> anomalies = records.Where(record => !record.Normal).ToList();
        List<MeasurementRecord> archive = records.ToList();
        Console.WriteLine($"  аномалий: {anomalies.Count}, в архиве: {archive.Count}");

        Console.WriteLine("-- Any: есть ли аномальная температура --");
        bool hotTemperature = anomalies.Any(record => record.Parameter == "temperature");
        Console.WriteLine($"  {(hotTemperature ? "да" : "нет")}");

        Console.WriteLine("-- MinBy и MaxBy: температура --");
        List<MeasurementRecord> temperatures = records.Where(record => record.Parameter == "temperature").ToList();
        Console.WriteLine($"  минимум: {temperatures.MinBy(record => record.Value)}");
        Console.WriteLine($"  максимум: {temperatures.MaxBy(record => record.Value)}");

        Console.WriteLine("-- Where + Select (ленивые, как std::views): параметры аномальных записей --");
        IEnumerable<string> anomalyNames = records.Where(record => !record.Normal).Select(record => record.Parameter);
        foreach (string name in anomalyNames)
        {
            Console.WriteLine($"  {name}");
        }

        Console.WriteLine("-- RemoveAll: убрать нормальные записи из архива --");
        archive.RemoveAll(record => record.Normal);
        Console.WriteLine($"  в архиве осталось: {archive.Count}");
        temperatures.RemoveAll(record => record.Value > 100.0);
        Console.WriteLine($"  температур после RemoveAll: {temperatures.Count}");

        Console.WriteLine("-- Select: значения температур --");
        temperatureValues = temperatures.Select(record => record.Value).ToList();
        Console.WriteLine($"  сумма: {temperatureValues.Sum()}");

        Console.WriteLine("-- OrderBy: записи по значению (исходный список не меняется) --");
        foreach (MeasurementRecord record in records.OrderBy(record => record.Value).Take(3))
        {
            Console.WriteLine($"  {record}");
        }

        Console.WriteLine("-- RemoveAll для реестра: аномальные измерения удаляются --");
        int removed = registry.RemoveAnomalies();
        Console.WriteLine($"  удалено: {removed}, в реестре осталось: {registry.Items.Count}");

        return anomalies;
    }

    private static void DemoVariant()
    {
        Console.WriteLine("\n===== 3. Вместо std::variant: абстрактная запись и switch =====");
        var events = new List<ReceptionEvent>
        {
            new PacketAccepted("P001", 10),
            new PacketRejected("P002", "нет части полей"),
            new LinkLost("NOAA-20", 6),
            new PacketAccepted("P004", 4),
        };
        foreach (ReceptionEvent receptionEvent in events)
        {
            string text = receptionEvent switch
            {
                PacketAccepted accepted => $"принят пакет {accepted.PacketId}, измерений: {accepted.MeasurementCount}",
                PacketRejected rejected => $"отклонён пакет {rejected.PacketId}: {rejected.Reason}",
                LinkLost lost => $"потеряна связь со спутником {lost.Satellite}, последнее измерение #{lost.LastNumber}",
                _ => throw new ArgumentOutOfRangeException(nameof(receptionEvent)),
            };
            Console.WriteLine($"  {text}");
        }
        int lostCount = events.Count(e => e is LinkLost);
        Console.WriteLine($"  потерь связи: {lostCount}");
    }

    private static void DemoCapture(MeasurementRegistry registry)
    {
        Console.WriteLine("\n===== 4. Захват переменных =====");
        List<MeasurementRecord> records = registry.ToRecords();
        double limit = 50.0;
        Func<MeasurementRecord, bool> isLarge = record => record.Value > limit;
        Console.WriteLine($"до изменения limit = {limit}: значений больше: {records.Count(isLarge)}");
        limit = 1000.0;
        Console.WriteLine($"после limit = {limit}: значений больше: {records.Count(isLarge)} (лямбда видит новое значение)");
        Console.WriteLine("В Java та же запись не скомпилируется: захватить можно только эффективно финальную переменную.");
        Console.WriteLine($"Лямбда внутри метода реестра (захват this): измерений станции NOAA-GS-1: {registry.CountFromStation()}");
    }

    private static void DemoFunctionField(GroundStation station)
    {
        Console.WriteLine("\n===== 5. Func в свойстве =====");
        var altitude = new TemperatureMeasurement(20.0, 0.0, 0.0, "2026-10-15T12:00", station, NewInstrument("T-200", 0.5));
        var detector = new FunctionDetector(value => value < -90.0 || value > 60.0);
        Console.WriteLine($"правило тропосферы, 20 градусов - аномалия: {(detector.IsAnomaly(altitude) ? "да" : "нет")}");
        detector.Rule = value => value < -80.0 || value > 0.0;
        Console.WriteLine($"правило стратосферы, 20 градусов - аномалия: {(detector.IsAnomaly(altitude) ? "да" : "нет")}");
        double upper = 30.0;
        detector.Rule = value => value > upper;
        Console.WriteLine($"правило с захватом upper = 30, 20 градусов - аномалия: {(detector.IsAnomaly(altitude) ? "да" : "нет")}");
    }

    // Обобщённых лямбд в C# нет: вместо них пишут обобщённый метод
    private static void PrintAll<T>(IEnumerable<T> items) => Console.WriteLine(string.Join("; ", items) + "; ");

    private static void DemoGenericMethod(List<MeasurementRecord> anomalies, List<double> temperatureValues)
    {
        Console.WriteLine("\n===== 6. Вместо обобщённой лямбды: обобщённый метод PrintAll<T> =====");
        Console.Write("string[]:                  ");
        PrintAll(Parameters);
        Console.Write("List<double>:              ");
        PrintAll(temperatureValues);
        Console.Write("List<MeasurementRecord>:   ");
        PrintAll(anomalies);
    }
}
