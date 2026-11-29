namespace Atmosphere;

/// <summary>Условная норма температуры у поверхности Земли, °C.</summary>
public sealed class TroposphereNorm : INormPolicy
{
    private const double MinValue = -90.0;
    private const double MaxValue = 60.0;

    public string Name => "тропосфера";

    public bool IsNormal(double value) => value >= MinValue && value <= MaxValue;
}
