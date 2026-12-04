using System;
using System.Collections.Generic;
using System.Linq;

namespace Atmosphere;

/// <summary>
/// Реестр измерений одной станции. Хранит измерения разных классов иерархии:
/// List хранит ссылки, поэтому умные указатели не нужны.
/// </summary>
public class MeasurementRegistry
{
    private readonly string _stationCode;
    private readonly List<BaseMeasurement> _items = new();

    public IReadOnlyList<BaseMeasurement> Items => _items;

    public MeasurementRegistry(string stationCode)
    {
        _stationCode = stationCode;
    }

    public void Add(BaseMeasurement item)
    {
        ArgumentNullException.ThrowIfNull(item);
        _items.Add(item);
    }

    /// <summary>Лямбда читает поле _stationCode: она захватывает this (аналог [this] в C++).</summary>
    public int CountFromStation() => _items.Count(item => item.StationCode == _stationCode);

    /// <summary>List.Sort с лямбдой-правилом сравнения: по времени, затем по номеру.</summary>
    public void SortByTime() =>
        _items.Sort((left, right) =>
        {
            int byTime = string.CompareOrdinal(left.Timestamp, right.Timestamp);
            return byTime != 0 ? byTime : left.Number.CompareTo(right.Number);
        });

    /// <summary>RemoveAll: удаляет аномальные измерения (аналог std::erase_if).</summary>
    public int RemoveAnomalies() => _items.RemoveAll(item => !item.IsNormal);

    /// <summary>Select: измерения -> записи (аналог std::ranges::transform).</summary>
    public List<MeasurementRecord> ToRecords() =>
        _items.Select(item => new MeasurementRecord(item.Number, item.Parameter, item.Value, item.IsNormal))
              .ToList();
}
