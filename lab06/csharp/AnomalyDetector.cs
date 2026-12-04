using System;

namespace Atmosphere;

/// <summary>
/// Детектор аномалий. Сам не знает, что считать нормой: поручает это объекту поведения.
/// </summary>
public class AnomalyDetector
{
    private INormPolicy _policy;

    /// <summary>Динамическое конфигурирование: правило можно заменить во время работы.</summary>
    public INormPolicy Policy
    {
        get => _policy;
        set
        {
            ArgumentNullException.ThrowIfNull(value);
            _policy = value;
        }
    }

    public string PolicyName => _policy.Name;

    /// <summary>Статическое конфигурирование: правило задаётся при создании.</summary>
    public AnomalyDetector(INormPolicy policy)
    {
        ArgumentNullException.ThrowIfNull(policy);
        _policy = policy;
    }

    public bool IsAnomaly(BaseMeasurement measurement) => !_policy.IsNormal(measurement.Value);
}
