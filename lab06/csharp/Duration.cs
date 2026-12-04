using System;

namespace Atmosphere;

/// <summary>
/// Интервал времени (например, между измерениями потока).
/// Значимый тип: копируется целиком, как класс Duration в C++.
/// </summary>
public readonly struct Duration : IEquatable<Duration>, IComparable<Duration>
{
    // internal: видно всем классам сборки, но не коду снаружи.
    // Это ближайший аналог friend из C++ (см. DurationFormatter).
    internal long Seconds { get; }

    public Duration(long minutes, int seconds = 0)
    {
        Seconds = minutes * 60 + seconds;
    }

    public static Duration FromSeconds(long totalSeconds) =>
        new(totalSeconds / 60, (int)(totalSeconds % 60));

    // Составные += и *= в C# получаются из + и * автоматически.
    public static Duration operator +(Duration left, Duration right) =>
        FromSeconds(left.Seconds + right.Seconds);

    public static Duration operator *(Duration interval, int count) =>
        FromSeconds(interval.Seconds * count);

    public static Duration operator *(int count, Duration interval) => interval * count;

    // Сравнения перегружаются только парами: == и !=, < и >, <= и >=
    public static bool operator ==(Duration left, Duration right) => left.Seconds == right.Seconds;

    public static bool operator !=(Duration left, Duration right) => !(left == right);

    public static bool operator <(Duration left, Duration right) => left.Seconds < right.Seconds;

    public static bool operator >(Duration left, Duration right) => left.Seconds > right.Seconds;

    public static bool operator <=(Duration left, Duration right) => left.Seconds <= right.Seconds;

    public static bool operator >=(Duration left, Duration right) => left.Seconds >= right.Seconds;

    public bool Equals(Duration other) => this == other;

    public override bool Equals(object? obj) => obj is Duration other && Equals(other);

    public override int GetHashCode() => Seconds.GetHashCode();

    public int CompareTo(Duration other) => Seconds.CompareTo(other.Seconds);

    // Вывод в C# - переопределённый ToString(), а не отдельный оператор
    public override string ToString() => DurationFormatter.Format(this);
}
