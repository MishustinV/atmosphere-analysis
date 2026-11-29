using System;

namespace Atmosphere;

/// <summary>Нарушено правило допустимости данных измерения.</summary>
public class InvalidMeasurementException : Exception
{
    public InvalidMeasurementException(string reason)
        : base($"некорректное измерение: {reason}")
    {
    }
}
