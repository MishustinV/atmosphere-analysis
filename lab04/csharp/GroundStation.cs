using System;

namespace Atmosphere;

/// <summary>Наземная станция приёма. Одну станцию делят многие измерения.</summary>
public class GroundStation
{
    public string Code { get; private set; }

    public GroundStation(string code)
    {
        Code = code;
    }

    public void Rename(string code) => Code = code;

    /// <summary>Поиск подстроки в коде станции.</summary>
    public bool Contains(string part) => Code.IndexOf(part, StringComparison.Ordinal) >= 0;

    /// <summary>Станция получает измерение (см. BaseMeasurement.SendTo).</summary>
    public void Receive(BaseMeasurement measurement)
    {
        Console.WriteLine($"Станция {Code} приняла: {measurement.Describe()}");
    }
}
