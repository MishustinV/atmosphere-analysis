using System;
using System.Collections.Generic;
using System.Globalization;
using System.Linq;
using System.Text;

namespace Atmosphere;

internal static class Program
{
    private static void Main()
    {
        Console.OutputEncoding = Encoding.UTF8;
        CultureInfo.CurrentCulture = CultureInfo.InvariantCulture;

        var station = new GroundStation("NOAA-GS-1");
        var storage = new List<BaseMeasurement>
        {
            new TemperatureMeasurement(25.5, 55.75, 37.62, "2026-10-15T10:00", station, NewInstrument("T-100", 0.5)),
            new PressureMeasurement(1013.2, 55.75, 37.62, "2026-10-15T10:00", station, NewInstrument("P-200", 0.1)),
            new HumidityMeasurement(60.0, 55.75, 37.62, "2026-10-15T10:01", station, NewInstrument("H-300", 1.0)),
            new HumidityMeasurement(120.0, 55.75, 37.62, "2026-10-15T10:02", station, NewInstrument("H-301", 1.0))
        };

        DemoOverloading(storage);
        DemoOperators(station);
        DemoOutput(storage);
        DemoGenericMethods(storage);
        DemoGenericClass(station);
    }

    private static Instrument NewInstrument(string name, double accuracy) => new(name, accuracy);

    private static void PrintFound(BaseMeasurement? measurement) =>
        Console.WriteLine(measurement is null ? "  не найдено" : $"  найдено: {measurement}");

    private static void DemoOverloading(List<BaseMeasurement> storage)
    {
        Console.WriteLine("\n===== 1. Перегрузка методов: Find =====");
        Console.WriteLine("-- Find(storage, 2): версия с номером --");
        PrintFound(MeasurementSearch.Find(storage, 2));
        Console.WriteLine("-- Find(storage, \"humidity\"): версия с названием параметра --");
        PrintFound(MeasurementSearch.Find(storage, "humidity"));
        Console.WriteLine("-- Find(storage, 99): ничего нет --");
        PrintFound(MeasurementSearch.Find(storage, 99));
    }

    private static void DemoOperators(GroundStation station)
    {
        Console.WriteLine("\n===== 2. Перегрузка операторов: Duration =====");
        var interval = new Duration(1, 30);
        Duration total = interval * 4 + new Duration(0, 45);
        Console.WriteLine($"interval * 4 + 0:45 = {total}");
        total += new Duration(2);
        Console.WriteLine($"после += 2:00       = {total}");
        total *= 2;
        Console.WriteLine($"после *= 2          = {total}");
        Console.WriteLine($"3 * interval        = {3 * interval}");
        Console.WriteLine($"interval < total:  {interval < total}");
        Console.WriteLine($"interval >= total: {interval >= total}");
        Console.WriteLine($"interval == 1:30:  {interval == new Duration(1, 30)}");
        Console.WriteLine($"interval != total: {interval != total}");

        Console.WriteLine("\n-- сравнение измерений: == и != поверх Equals и GetHashCode --");
        var first = new TemperatureMeasurement(20.0, 1.0, 2.0, "2026-10-15T09:00", station, NewInstrument("T-1", 0.5));
        var second = new TemperatureMeasurement(20.0, 1.0, 2.0, "2026-10-15T09:00", station, NewInstrument("T-2", 0.3));
        var third = new PressureMeasurement(20.0, 1.0, 2.0, "2026-10-15T09:00", station, NewInstrument("P-1", 0.1));
        Console.WriteLine($"first == second (одно содержимое, разные приборы): {first == second}");
        Console.WriteLine($"first != second:                                  {first != second}");
        Console.WriteLine($"first == third (другой тип):                      {first == third}");
        Console.WriteLine($"ReferenceEquals(first, second):                   {ReferenceEquals(first, second)}");
    }

    private static void DemoOutput(List<BaseMeasurement> storage)
    {
        Console.WriteLine("\n===== 3. Вывод: ToString() вместо operator<< и friend =====");
        Console.WriteLine($"Duration: {new Duration(1, 30)}");
        Console.WriteLine("Иерархия через переменную типа BaseMeasurement:");
        foreach (BaseMeasurement item in storage)
        {
            Console.WriteLine($"  {item}");
        }
        Console.WriteLine("(Duration.Seconds - internal: его читает DurationFormatter из той же сборки)");
    }

    private static void DemoGenericMethods(List<BaseMeasurement> storage)
    {
        Console.WriteLine("\n===== 4. Обобщённые методы с ограничением INumber =====");
        int anomalies = storage.Count(item => !item.IsNormal);
        Console.WriteLine($"Percent<int>: аномальных {anomalies} из {storage.Count} = {Statistics.Percent(anomalies, storage.Count)} %");
        Console.WriteLine($"Percent<int>(3, 12)       = {Statistics.Percent(3, 12)}");
        Console.WriteLine($"Percent<double>(1.5, 6.0) = {Statistics.Percent(1.5, 6.0)}");
        Console.WriteLine($"Percent(3, 12.0)          = {Statistics.Percent(3, 12.0)} (в C# T выводится как double)");
        Console.WriteLine($"Average<int>:    {Statistics.Average(new List<int> { 3, 5, 10 })}");
        Console.WriteLine($"Average<double>: {Statistics.Average(new List<double> { 1.5, 2.5, 5.0 })}");
        try
        {
            Console.WriteLine(Statistics.Percent(1, 0));
        }
        catch (ArgumentException ex)
        {
            Console.WriteLine($"Перехвачено: {ex.Message}");
        }
        // Statistics.Percent("3", "12");             // не компилируется: string не INumber<string>
        // Statistics.Percent(new Duration(3), new Duration(12)); // не компилируется: Duration не INumber
    }

    private static void DemoGenericClass(GroundStation station)
    {
        Console.WriteLine("\n===== 5. Обобщённый класс AlertCatalog<T> =====");
        var temperatures = new AlertCatalog<TemperatureMeasurement>("Температура");
        temperatures.Add(new TemperatureMeasurement(120.0, 0.0, 0.0, "2026-10-15T11:00", station, NewInstrument("T-A", 0.5)));
        temperatures.Add(new TemperatureMeasurement(20.0, 0.0, 0.0, "2026-10-15T11:01", station, NewInstrument("T-B", 0.5)));

        var pressures = new AlertCatalog<PressureMeasurement>("Давление");
        pressures.Add(new PressureMeasurement(-5.0, 0.0, 0.0, "2026-10-15T11:02", station, NewInstrument("P-A", 0.1)));
        pressures.Add(new PressureMeasurement(1013.2, 0.0, 0.0, "2026-10-15T11:03", station, NewInstrument("P-B", 0.1)));

        Console.WriteLine("-- обычные методы --");
        Console.WriteLine($"{temperatures.Name}: тревог {temperatures.CountAlerts()} из {temperatures.Count}");
        Console.WriteLine($"{pressures.Name}: тревог {pressures.CountAlerts()} из {pressures.Count}");
        Console.WriteLine($"temperatures[0] - точный тип TemperatureMeasurement: {temperatures[0].GetKind()}, {temperatures[0].Describe()}");

        Console.WriteLine("-- обобщённый метод TakeAll<U> --");
        var all = new AlertCatalog<IAlertable>("Все источники тревог");
        all.TakeAll(temperatures);
        all.TakeAll(pressures);
        Console.WriteLine($"{all.Name}: {all.Count} (в temperatures: {temperatures.Count}, в pressures: {pressures.Count})");

        Console.WriteLine("-- ForEach и обобщённый метод Select<TResult> --");
        all.ForEach(item => Console.WriteLine(item.NeedsAlert ? $"  ТРЕВОГА: {item.AlertText}" : "  в норме"));
        List<string> states = all.Select(item => item.NeedsAlert ? "тревога" : "норма");
        Console.WriteLine($"Select: {string.Join(", ", states)}");
        // var bad = new AlertCatalog<HumidityMeasurement>("Влажность"); // не компилируется: нет IAlertable
        // temperatures.TakeAll(all);                                    // не компилируется: IAlertable не наследник TemperatureMeasurement
    }
}
