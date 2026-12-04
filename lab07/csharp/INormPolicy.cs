namespace Atmosphere;

/// <summary>Объект поведения: что считать нормой для значения.</summary>
public interface INormPolicy
{
    string Name { get; }
    bool IsNormal(double value);
}
