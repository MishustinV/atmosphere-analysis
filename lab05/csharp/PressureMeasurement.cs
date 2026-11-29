using System;
using static System.Math;

namespace Atmosphere;

public class PressureMeasurement : BaseMeasurement, IAlertable
{
    public PressureMeasurement()
    {
        Console.WriteLine($"PressureMeasurement(): #{Number}");
    }

    public PressureMeasurement(double value, double latitude, double longitude,
                               string timestamp, GroundStation station, Instrument instrument)
        : base(value, latitude, longitude, timestamp, station, instrument)
    {
        Console.WriteLine($"PressureMeasurement(): #{Number}");
    }

    public PressureMeasurement(PressureMeasurement other) : base(other)
    {
        Console.WriteLine($"PressureMeasurement(копия): #{Number} <- #{other.Number}");
    }

    public override bool IsNormal => Value >= 0.0;

    public override string Parameter => "pressure";

    // sealed override: единицу измерения в потомках менять нельзя
    public sealed override string Unit => "гПа";

    // new скрывает BaseMeasurement.GetKind(), а не переопределяет: метод не виртуальный
    public new string GetKind() => "давление";

    public override BaseMeasurement Clone() => new PressureMeasurement(this);

    // Заменяет метод базового класса полностью, base.Describe() не вызывается.
    // Пользуется protected-методом Header().
    public override string Describe() =>
        $"{Header()} ({Round(Value * 0.750062, 1)} мм рт. ст.), станция {StationCode}";

    public bool NeedsAlert => !IsNormal;

    public string AlertText => $"давление {Value} {Unit} вне нормы";
}
