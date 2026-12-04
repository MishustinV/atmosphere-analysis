namespace Atmosphere;

/// <summary>
/// Запись об измерении для обработки запросами: простое значение с автоматическими
/// Equals, GetHashCode и ToString.
/// </summary>
public record MeasurementRecord(int Number, string Parameter, double Value, bool Normal)
{
    public override string ToString() =>
        $"#{Number} {Parameter}={Value}{(Normal ? "" : " (аномалия)")}";
}
