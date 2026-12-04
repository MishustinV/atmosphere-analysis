using System;

namespace Atmosphere;

/// <summary>
/// Детектор аномалий, у которого правило хранится в свойстве типа Func и задаётся лямбдой.
/// Сравните с AnomalyDetector из ЛР 5: там правило было объектом интерфейса INormPolicy.
/// </summary>
public class FunctionDetector
{
    private Func<double, bool> _rule;

    /// <summary>Принимает значение, возвращает «аномалия». Правило можно заменить.</summary>
    public Func<double, bool> Rule
    {
        get => _rule;
        set
        {
            ArgumentNullException.ThrowIfNull(value);
            _rule = value;
        }
    }

    public FunctionDetector(Func<double, bool> rule)
    {
        ArgumentNullException.ThrowIfNull(rule);
        _rule = rule;
    }

    public bool IsAnomaly(BaseMeasurement measurement) => _rule(measurement.Value);
}
