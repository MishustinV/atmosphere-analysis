using System;

namespace Atmosphere;

/// <summary>Превышена вместимость контейнера предметной области.</summary>
public class CapacityExceededException : Exception
{
    public CapacityExceededException(string message) : base(message)
    {
    }
}
