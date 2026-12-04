using System;
using System.Collections.Generic;
using System.Numerics;

namespace Atmosphere;

/// <summary>Обобщённые методы с ограничением INumber (нужен .NET 7 и новее).</summary>
public static class Statistics
{
    /// <summary>Доля части от целого в процентах. Принимает только числовые типы.</summary>
    public static double Percent<T>(T part, T whole) where T : INumber<T>
    {
        if (T.IsZero(whole))
        {
            throw new ArgumentException("Percent: whole == 0");
        }
        return 100.0 * double.CreateChecked(part) / double.CreateChecked(whole);
    }

    /// <summary>Среднее значение набора. Принимает только числовые типы.</summary>
    public static double Average<T>(IReadOnlyList<T> values) where T : INumber<T>
    {
        if (values.Count == 0)
        {
            throw new ArgumentException("Average: пустой набор");
        }

        double sum = 0.0;
        foreach (T value in values)
        {
            sum += double.CreateChecked(value);
        }
        return sum / values.Count;
    }
}
