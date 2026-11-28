using System;
using static System.Math;

namespace Atmosphere;

public class TemperatureMeasurement : BaseMeasurement
{
    public TemperatureMeasurement()
    {
        Console.WriteLine($"TemperatureMeasurement(): #{Number}");
    }

    public TemperatureMeasurement(double value, double latitude, double longitude,
                                  string timestamp, GroundStation station, Instrument instrument)
        : base(value, latitude, longitude, timestamp, station, instrument)
    {
        Console.WriteLine($"TemperatureMeasurement(): #{Number}");
    }

    public TemperatureMeasurement(TemperatureMeasurement other) : base(other)
    {
        Console.WriteLine($"TemperatureMeasurement(копия): #{Number} <- #{other.Number}");
    }

    public override bool IsNormal => Value >= -273.15 && Value <= 100.0;

    public override string Parameter => "temperature";

    public override string Unit => "°C";

    public override BaseMeasurement Clone() => new TemperatureMeasurement(this);

    // Дополняет метод базового класса: сначала вызывает base.Describe()
    public override string Describe() => $"{base.Describe()}, {Round(Value + 273.15, 2)} K";
}
