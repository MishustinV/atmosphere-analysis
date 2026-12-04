using System.Collections.Generic;

namespace Atmosphere;

/// <summary>
/// Перегрузка: одно имя действия, разные параметры.
/// Версию выбирает компилятор по типу второго аргумента.
/// </summary>
public static class MeasurementSearch
{
    public static BaseMeasurement? Find(IReadOnlyList<BaseMeasurement> storage, int number)
    {
        foreach (BaseMeasurement item in storage)
        {
            if (item.Number == number)
            {
                return item;
            }
        }
        return null;
    }

    public static BaseMeasurement? Find(IReadOnlyList<BaseMeasurement> storage, string parameter)
    {
        foreach (BaseMeasurement item in storage)
        {
            if (item.Parameter == parameter)
            {
                return item;
            }
        }
        return null;
    }
}
