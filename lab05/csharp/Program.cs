using System;
using System.Globalization;
using System.Text;

namespace Atmosphere;

internal static class Program
{
    private static void Main()
    {
        Console.OutputEncoding = Encoding.UTF8;
        CultureInfo.CurrentCulture = CultureInfo.InvariantCulture;

        var station = new GroundStation("NOAA-GS-1");

        DemoInterface(station);
        DemoBinding(station);
        DemoTypeCheck(station);
        DemoConfiguration(station);
        DemoComparable(station);
        DemoExceptions(station);
    }

    private static Instrument NewInstrument(string name, double accuracy) => new(name, accuracy);

    private static void DemoInterface(GroundStation station)
    {
        Console.WriteLine("===== 1. Интерфейс IAlertable: код работает через контракт =====");
        var center = new AlertCenter();
        var hot = new TemperatureMeasurement(120.0, 55.75, 37.62, "2026-10-15T10:00",
                                             station, NewInstrument("T-100", 0.5));
        var calm = new PressureMeasurement(1013.2, 55.75, 37.62, "2026-10-15T10:00",
                                           station, NewInstrument("P-200", 0.1));
        Console.WriteLine("-- AlertCenter.Process(IAlertable) принимает любой класс-реализацию --");
        center.Process(hot);
        center.Process(calm);

        Console.WriteLine("\n===== 2. Класс наследует BaseMeasurement и реализует IAlertable =====");
        BaseMeasurement asBase = hot;
        IAlertable asAlertable = hot;
        Console.WriteLine($"Как BaseMeasurement: {asBase.Describe()}");
        Console.WriteLine($"Как IAlertable:      {asAlertable.AlertText}");
    }

    private static void DemoBinding(GroundStation station)
    {
        Console.WriteLine("\n===== 3. Раннее и позднее связывание =====");
        BaseMeasurement[] items =
        {
            new TemperatureMeasurement(25.5, 55.75, 37.62, "2026-10-15T10:00",
                                       station, NewInstrument("T-101", 0.5)),
            new PressureMeasurement(1013.2, 55.75, 37.62, "2026-10-15T10:00",
                                    station, NewInstrument("P-201", 0.1)),
            new HumidityMeasurement(60.0, 55.75, 37.62, "2026-10-15T10:01",
                                    station, NewInstrument("H-300", 1.0))
        };

        Console.WriteLine("-- вызов через переменную типа BaseMeasurement --");
        foreach (BaseMeasurement item in items)
        {
            Console.WriteLine($"GetKind() (без virtual, скрыт через new): {item.GetKind()}");
            Console.WriteLine($"Describe() (virtual и override):          {item.Describe()}");
        }

        Console.WriteLine("-- тот же метод через переменную типа наследника --");
        var temperature = (TemperatureMeasurement)items[0];
        Console.WriteLine($"temperature.GetKind(): {temperature.GetKind()}");
    }

    private static void DemoTypeCheck(GroundStation station)
    {
        Console.WriteLine("\n===== 4. Проверка типа во время выполнения: is и as =====");
        var center = new AlertCenter();
        BaseMeasurement[] items =
        {
            new TemperatureMeasurement(25.5, 0.0, 0.0, "2026-10-15T10:00", station, NewInstrument("T-102", 0.5)),
            new PressureMeasurement(1013.2, 0.0, 0.0, "2026-10-15T10:00", station, NewInstrument("P-202", 0.1)),
            new HumidityMeasurement(60.0, 0.0, 0.0, "2026-10-15T10:01", station, NewInstrument("H-301", 1.0))
        };

        Console.WriteLine("-- is внутри AlertCenter.TryProcess --");
        foreach (BaseMeasurement item in items)
        {
            center.TryProcess(item);
        }

        Console.WriteLine("-- as возвращает null, если тип не подходит --");
        IAlertable? maybe = items[2] as IAlertable;
        Console.WriteLine($"items[2] as IAlertable == null: {maybe is null}");
    }

    private static void DemoConfiguration(GroundStation station)
    {
        Console.WriteLine("\n===== 5. Конфигурирование: объект поведения INormPolicy =====");
        var altitude = new TemperatureMeasurement(20.0, 0.0, 0.0, "2026-10-15T12:00",
                                                  station, NewInstrument("T-200", 0.5));
        var detector = new AnomalyDetector(new TroposphereNorm());
        Console.WriteLine($"Норма: {detector.PolicyName}, 20 градусов аномалия: {(detector.IsAnomaly(altitude) ? "да" : "нет")}");

        Console.WriteLine("-- правило заменено во время работы --");
        detector.Policy = new StratosphereNorm();
        Console.WriteLine($"Норма: {detector.PolicyName}, 20 градусов аномалия: {(detector.IsAnomaly(altitude) ? "да" : "нет")}");
    }

    private static void DemoComparable(GroundStation station)
    {
        Console.WriteLine("\n===== 6. Стандартный интерфейс IComparable =====");
        BaseMeasurement[] measurements =
        {
            new TemperatureMeasurement(1.0, 0.0, 0.0, "2026-10-15T12:00", station, NewInstrument("T-1", 0.5)),
            new PressureMeasurement(1000.0, 0.0, 0.0, "2026-10-15T09:00", station, NewInstrument("P-1", 0.1)),
            new HumidityMeasurement(50.0, 0.0, 0.0, "2026-10-15T10:30", station, NewInstrument("H-1", 1.0))
        };

        Console.WriteLine("До сортировки:");
        foreach (BaseMeasurement m in measurements)
        {
            Console.WriteLine($"  {m.Timestamp} {m.Parameter}");
        }
        Console.WriteLine($"Реализован IComparable: {measurements[0] is IComparable<BaseMeasurement>}");

        Array.Sort(measurements);

        Console.WriteLine("После Array.Sort (по времени):");
        foreach (BaseMeasurement m in measurements)
        {
            Console.WriteLine($"  {m.Timestamp} {m.Parameter}");
        }
    }

    private static void DemoExceptions(GroundStation station)
    {
        Console.WriteLine("\n===== 7. Исключения =====");

        Console.WriteLine("-- 7.1 некорректное значение: InvalidMeasurementException --");
        int numbersBefore = BaseMeasurement.CreatedCount;
        try
        {
            var fine = new TemperatureMeasurement(10.0, 0.0, 0.0, "2026-10-15T13:00",
                                                  station, NewInstrument("T-A", 0.3));
            Console.WriteLine($"fine создан (#{fine.Number}), создаём измерение с NaN");
            _ = new TemperatureMeasurement(double.NaN, 0.0, 0.0, "2026-10-15T13:01",
                                           station, NewInstrument("T-B", 0.3));
            Console.WriteLine("до этой строки управление не дойдёт");
        }
        catch (InvalidMeasurementException ex)
        {
            Console.WriteLine($"Перехвачено: {ex.Message}");
        }
        Console.WriteLine($"Номеров израсходовано: {BaseMeasurement.CreatedCount - numbersBefore} (только на fine)");

        Console.WriteLine("\n-- 7.2 переполнение пакета: PacketFullException --");
        BaseMeasurement[] data =
        {
            new TemperatureMeasurement(1.0, 0.0, 0.0, "2026-10-15T14:00", station, NewInstrument("T-1", 0.5)),
            new TemperatureMeasurement(2.0, 0.0, 0.0, "2026-10-15T14:01", station, NewInstrument("T-2", 0.5)),
            new TemperatureMeasurement(3.0, 0.0, 0.0, "2026-10-15T14:02", station, NewInstrument("T-3", 0.5))
        };
        var main = new Packet("P001", 2);
        var spare = new Packet("P002", 5);
        foreach (BaseMeasurement measurement in data)
        {
            Distribute(measurement, main, spare);
        }
        Console.WriteLine($"В основном пакете: {main.Count}, в запасном: {spare.Count}");

        Console.WriteLine("\n-- 7.3 пустое измерение и строгая гарантия --");
        int countBefore = main.Count;
        try
        {
            main.AddMeasurement(null!);
        }
        catch (ArgumentNullException ex)
        {
            Console.WriteLine($"Перехвачено ArgumentNullException, параметр: {ex.ParamName}");
        }
        Console.WriteLine($"Измерений в пакете до и после неудачной попытки: {countBefore} и {main.Count}");

        Console.WriteLine("\n-- 7.4 переполнение потока и блок finally --");
        var stream = new DataStream("NOAA-20", "P001", 2);
        TryAddPacket(stream, "P002");
        TryAddPacket(stream, "P003");
    }

    // Здесь понятно, что делать с переполнением: измерение уходит в запасной пакет.
    // Если переполнен и запасной, исключение полетит дальше.
    private static void Distribute(BaseMeasurement measurement, Packet main, Packet spare)
    {
        try
        {
            main.AddMeasurement(measurement);
            Console.WriteLine($"  измерение #{measurement.Number} -> пакет {main.Id}");
        }
        catch (PacketFullException ex)
        {
            Console.WriteLine($"  {ex.Message}: измерение #{measurement.Number} -> запасной пакет {spare.Id}");
            spare.AddMeasurement(measurement);
        }
    }

    // Обработчики идут от частного типа к общему; finally выполняется при любом исходе.
    private static void TryAddPacket(DataStream stream, string packetId)
    {
        try
        {
            stream.AddPacket(packetId);
            Console.WriteLine($"Пакет {packetId} добавлен");
        }
        catch (PacketFullException ex)
        {
            Console.WriteLine($"Пакет: {ex.Message}");
        }
        catch (CapacityExceededException ex)
        {
            Console.WriteLine($"Превышена вместимость: {ex.Message}");
        }
        finally
        {
            Console.WriteLine($"finally: попытка добавить пакет {packetId} учтена");
        }
    }
}
