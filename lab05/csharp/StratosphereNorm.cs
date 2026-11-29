namespace Atmosphere;

/// <summary>Условная норма температуры в стратосфере, °C.</summary>
public sealed class StratosphereNorm : INormPolicy
{
    private const double MinValue = -80.0;
    private const double MaxValue = 0.0;

    public string Name => "стратосфера";

    public bool IsNormal(double value) => value >= MinValue && value <= MaxValue;
}
