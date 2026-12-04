namespace Atmosphere;

/// <summary>
/// Читает internal-свойство Duration.Seconds. Доступ получает не одна функция, как при friend,
/// а все классы сборки: так устроен internal.
/// </summary>
internal static class DurationFormatter
{
    public static string Format(Duration duration) =>
        $"{duration.Seconds / 60}:{duration.Seconds % 60:D2} мин";
}
