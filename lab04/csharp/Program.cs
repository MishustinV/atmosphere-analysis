using System;
using System.Globalization;
using System.Text;
using MeasurementSet = System.Collections.Generic.HashSet<Atmosphere.BaseMeasurement>;

namespace Atmosphere;

internal static class Program
{
    private static void Main()
    {
        Console.OutputEncoding = Encoding.UTF8;
        CultureInfo.CurrentCulture = CultureInfo.InvariantCulture;

        var station = new GroundStation("NOAA-GS-1");

        DemoConstructors(station);
        BaseMeasurement[] items = DemoHierarchy(station);
        DemoCopying();
        DemoClone(items);
        DemoEquals(station);
        DemoThis(station);
        DemoStrings(items, station);
        DemoStatics(station);
        DemoPacket(items);
    }

    private static Instrument NewInstrument(string name, double accuracy) => new(name, accuracy);

    private static void DemoConstructors(GroundStation station)
    {
        Console.WriteLine("===== 1. Конструкторы и порядок вызова =====");
        Console.WriteLine("-- по умолчанию (this(...) передаёт значения по умолчанию) --");
        _ = new TemperatureMeasurement();

        Console.WriteLine("-- с параметрами (: base(...) вызывает базовый конструктор первым) --");
        _ = new TemperatureMeasurement(25.5, 55.75, 37.62, "2026-10-15T10:00",
                                       station, NewInstrument("T-100", 0.5));
    }

    private static BaseMeasurement[] DemoHierarchy(GroundStation station)
    {
        Console.WriteLine("\n===== 2. Массив BaseMeasurement разных наследников =====");
        BaseMeasurement[] items =
        {
            new TemperatureMeasurement(25.5, 55.75, 37.62, "2026-10-15T10:00",
                                       station, NewInstrument("T-100", 0.5)),
            new PressureMeasurement(1013.2, 55.75, 37.62, "2026-10-15T10:00",
                                    station, NewInstrument("P-200", 0.1)),
            new HumidityMeasurement(120.0, 55.75, 37.62, "2026-10-15T10:01",
                                    station, NewInstrument("H-300", 1.0))
        };

        Console.WriteLine("\n-- работа через ссылку на базовый класс --");
        foreach (BaseMeasurement item in items)
        {
            Console.WriteLine(item);
        }
        return items;
    }

    private static void DemoCopying()
    {
        Console.WriteLine("\n===== 3. Поверхностная и глубокая копия =====");
        var copyStation = new GroundStation("NOAA-GS-2");
        var original = new TemperatureMeasurement(18.0, 0.0, 0.0, "2026-10-15T12:00",
                                                  copyStation, NewInstrument("T-200", 0.5));

        Console.WriteLine("\n-- ShallowCopy (MemberwiseClone): станция и прибор общие --");
        BaseMeasurement shallow = original.ShallowCopy();
        Console.WriteLine($"номер оригинала: #{original.Number}, номер поверхностной копии: #{shallow.Number}");
        shallow.RenameStation("MOSCOW-GS-7");
        shallow.CalibrateInstrument(0.1);
        Console.WriteLine($"оригинал: станция {original.StationCode}, точность прибора {original.InstrumentAccuracy}");
        Console.WriteLine($"копия:    станция {shallow.StationCode}, точность прибора {shallow.InstrumentAccuracy}");

        Console.WriteLine("\n-- DeepCopy: прибор у копии свой, станция общая по смыслу --");
        BaseMeasurement deep = original.DeepCopy();
        Console.WriteLine($"номер глубокой копии: #{deep.Number}");
        deep.CalibrateInstrument(0.01);
        Console.WriteLine($"оригинал: точность прибора {original.InstrumentAccuracy}");
        Console.WriteLine($"копия:    точность прибора {deep.InstrumentAccuracy}");
        deep.RenameStation("KAZAN-GS-3");
        Console.WriteLine($"после переименования станции через копию, оригинал: {original.StationCode}");
    }

    private static void DemoClone(BaseMeasurement[] items)
    {
        Console.WriteLine("\n===== 4. Clone() через ссылку на базовый класс =====");
        BaseMeasurement twin = items[1].Clone();
        twin.CalibrateInstrument(0.02);
        Console.WriteLine($"оригинал: {items[1]}, точность {items[1].InstrumentAccuracy}");
        Console.WriteLine($"копия:    {twin}, точность {twin.InstrumentAccuracy}");
    }

    private static void DemoEquals(GroundStation station)
    {
        Console.WriteLine("\n===== 5. Сравнение по содержимому: Equals и GetHashCode =====");
        var x = new TemperatureMeasurement(20.0, 1.0, 2.0, "2026-10-15T09:00",
                                           station, NewInstrument("T-1", 0.5));
        var y = new TemperatureMeasurement(20.0, 1.0, 2.0, "2026-10-15T09:00",
                                           station, NewInstrument("T-2", 0.3));
        Console.WriteLine($"x == y (ссылки):        {x == y}");
        Console.WriteLine($"x.Equals(y) (значения): {x.Equals(y)}");
        Console.WriteLine($"хеш-коды равны:         {x.GetHashCode() == y.GetHashCode()}");

        var set = new MeasurementSet { x, y };
        Console.WriteLine($"В множестве после добавления x и y: {set.Count} элемент");
    }

    private static void DemoThis(GroundStation station)
    {
        Console.WriteLine("\n===== 6. this =====");
        var measurement = new TemperatureMeasurement(10.0, 0.0, 0.0, "2026-10-15T13:00",
                                                     station, NewInstrument("T-A", 0.3));
        Console.WriteLine("-- сцепление вызовов: CalibrateInstrument возвращает this --");
        measurement.CalibrateInstrument(0.2).CalibrateInstrument(0.15);
        Console.WriteLine($"точность прибора: {measurement.InstrumentAccuracy}");

        Console.WriteLine("-- передача текущего объекта другому объекту --");
        measurement.SendTo(station);
    }

    private static void DemoStrings(BaseMeasurement[] items, GroundStation station)
    {
        Console.WriteLine("\n===== 7. Строки =====");
        BaseMeasurement first = items[0];
        string label = first.StationCode + ": " + first.Parameter + " за " + first.Date;
        label += " в " + first.Time;
        Console.WriteLine($"Конкатенация: {label}");
        Console.WriteLine($"Дата: {first.Date}, время: {first.Time}");
        Console.WriteLine($"Станция содержит \"NOAA\": {station.Contains("NOAA")}");
        Console.WriteLine($"Станция содержит \"ESA\":  {station.Contains("ESA")}");
        Console.WriteLine($"temperature == temperature: {first.Parameter == "temperature"}");
        Console.WriteLine($"temperature == pressure:    {first.Parameter == items[1].Parameter}");
    }

    private static void DemoStatics(GroundStation station)
    {
        Console.WriteLine("\n===== 8. Статические члены =====");
        Console.WriteLine($"Создано номеров измерений: {BaseMeasurement.CreatedCount}");
        var extra = new TemperatureMeasurement(5.0, 0.0, 0.0, "2026-10-15T14:00",
                                               station, NewInstrument("T-X", 0.5));
        Console.WriteLine($"Новое измерение получило номер #{extra.Number}, всего номеров: {BaseMeasurement.CreatedCount}");
    }

    private static void DemoPacket(BaseMeasurement[] items)
    {
        Console.WriteLine("\n===== 9. Иерархия в пакете (продолжение ЛР 3) =====");
        var packet = new Packet("P001", 5);
        packet.AddMeasurement(items[0]);
        packet.AddMeasurement(items[1]);
        Console.WriteLine(packet);
    }
}
