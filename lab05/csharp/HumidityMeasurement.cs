using System;

namespace Atmosphere;

// sealed: от этого класса дальше не наследуются
public sealed class HumidityMeasurement : BaseMeasurement
{
    public HumidityMeasurement()
    {
        Console.WriteLine($"HumidityMeasurement(): #{Number}");
    }

    public HumidityMeasurement(double value, double latitude, double longitude,
                               string timestamp, GroundStation station, Instrument instrument)
        : base(value, latitude, longitude, timestamp, station, instrument)
    {
        Console.WriteLine($"HumidityMeasurement(): #{Number}");
    }

    public HumidityMeasurement(HumidityMeasurement other) : base(other)
    {
        Console.WriteLine($"HumidityMeasurement(копия): #{Number} <- #{other.Number}");
    }

    public override bool IsNormal => Value >= 0.0 && Value <= 100.0;

    public override string Parameter => "humidity";

    public override string Unit => "%";

    // new скрывает BaseMeasurement.GetKind(), а не переопределяет: метод не виртуальный
    public new string GetKind() => "влажность";

    public override BaseMeasurement Clone() => new HumidityMeasurement(this);
}
