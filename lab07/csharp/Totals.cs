using System;

namespace Atmosphere;

public static class Totals
{
    /// <summary>
    /// ReadOnlySpan: одно «окно» на массив или его часть, ничего не копирует и ничем не владеет.
    /// Span нельзя хранить в поле класса и использовать внутри лямбды.
    /// </summary>
    public static double SumOf(ReadOnlySpan<double> values)
    {
        double sum = 0.0;
        foreach (double value in values)
        {
            sum += value;
        }
        return sum;
    }
}
