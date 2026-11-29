using System;
using System.Collections.Generic;
using System.Text;

namespace Atmosphere;

/// <summary>
/// Фрагмент потока, содержащий набор измерений.
/// Связь с BaseMeasurement - агрегация: измерения создаются снаружи и передаются готовыми.
/// </summary>
public class Packet
{
    private readonly List<BaseMeasurement> _measurements = new();

    public string Id { get; }
    public int MaxCapacity { get; }
    public int Count => _measurements.Count;

    public Packet(string id, int maxCapacity = 10)
    {
        ArgumentException.ThrowIfNullOrWhiteSpace(id);
        ArgumentOutOfRangeException.ThrowIfNegativeOrZero(maxCapacity);

        Id = id;
        MaxCapacity = maxCapacity;
    }

    /// <exception cref="PacketFullException">Пакет переполнен.</exception>
    public void AddMeasurement(BaseMeasurement measurement)
    {
        // Все проверки идут до изменения пакета: при исключении пакет остаётся прежним.
        ArgumentNullException.ThrowIfNull(measurement);

        if (Count >= MaxCapacity)
        {
            throw new PacketFullException(Id, MaxCapacity);
        }

        _measurements.Add(measurement);
    }

    public bool RemoveMeasurement(BaseMeasurement measurement)
    {
        return _measurements.Remove(measurement);
    }

    public override string ToString()
    {
        var sb = new StringBuilder();
        sb.Append($"Пакет {Id} содержит {Count} измерений:");
        foreach (BaseMeasurement m in _measurements)
        {
            sb.AppendLine();
            sb.Append(m);
        }
        return sb.ToString();
    }
}
