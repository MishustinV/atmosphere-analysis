using System;

namespace Atmosphere;

/// <summary>
/// Абстрактный базовый класс: одно измерение параметра атмосферы.
/// Что именно измерено и что считать нормой, знают только наследники.
/// </summary>
public abstract class BaseMeasurement : IComparable<BaseMeasurement>
{
    // Общий счётчик на все измерения (статическое поле)
    private static int _lastNumber;

    // Станция общая для многих измерений: копии делят её
    private GroundStation _station;
    // Прибор у каждого измерения свой: глубокая копия создаёт новый экземпляр
    private Instrument _instrument;

    public int Number { get; private set; }
    public double Value { get; }
    public double Latitude { get; }
    public double Longitude { get; }
    public string Timestamp { get; }

    public string StationCode => _station.Code;
    public string InstrumentName => _instrument.Name;
    public double InstrumentAccuracy => _instrument.Accuracy;

    /// <summary>Дата из метки вида 2026-10-15T10:00 (IndexOf, Substring).</summary>
    public string Date
    {
        get
        {
            int pos = Timestamp.IndexOf('T');
            return pos < 0 ? Timestamp : Timestamp.Substring(0, pos);
        }
    }

    /// <summary>Время из метки вида 2026-10-15T10:00.</summary>
    public string Time
    {
        get
        {
            int pos = Timestamp.IndexOf('T');
            return pos < 0 ? string.Empty : Timestamp.Substring(pos + 1);
        }
    }

    // Статические члены
    public static int CreatedCount => _lastNumber;
    public static int NextNumber() => ++_lastNumber;

    /// <summary>
    /// Не виртуальный метод: версия выбирается при компиляции по типу переменной (раннее связывание).
    /// </summary>
    public string GetKind() => "измерение";

    // Абстрактные члены: у каждого наследника своя реализация
    public abstract bool IsNormal { get; }
    public abstract string Parameter { get; }
    public abstract string Unit { get; }
    public abstract BaseMeasurement Clone();

    // Есть реализация; наследник может её дополнить или заменить
    public virtual string Describe() =>
        $"{Header()} [станция {StationCode}, прибор {InstrumentName}], {(IsNormal ? "норма" : "аномалия")}";

    public override string ToString() => Describe();

    // Конструктор по умолчанию передаёт значения по умолчанию основному конструктору
    protected BaseMeasurement()
        : this(0.0, 0.0, 0.0, "1970-01-01T00:00",
               new GroundStation("unknown"), new Instrument("unknown", 0.0))
    {
    }

    protected BaseMeasurement(double value, double latitude, double longitude,
                              string timestamp, GroundStation station, Instrument instrument)
    {
        if (double.IsNaN(value) || double.IsInfinity(value))
        {
            throw new InvalidMeasurementException("значение не может быть NaN или бесконечностью");
        }

        ArgumentException.ThrowIfNullOrWhiteSpace(timestamp);
        ArgumentNullException.ThrowIfNull(station);
        ArgumentNullException.ThrowIfNull(instrument);

        Number = NextNumber();
        Value = value;
        Latitude = latitude;
        Longitude = longitude;
        Timestamp = timestamp;
        _station = station;
        _instrument = instrument;

        Console.WriteLine($"BaseMeasurement(): #{Number}");
    }

    // Конструктор копирования: станция общая, прибор свой (глубокое копирование).
    // Новый объект проходит через основной конструктор и получает новый номер.
    protected BaseMeasurement(BaseMeasurement other)
        : this(other.Value, other.Latitude, other.Longitude, other.Timestamp,
               other._station, new Instrument(other._instrument))
    {
    }

    /// <summary>Поверхностная копия: MemberwiseClone копирует поля как есть, ссылки остаются общими.</summary>
    public BaseMeasurement ShallowCopy() => (BaseMeasurement)MemberwiseClone();

    /// <summary>Глубокая копия: прибор заменяется своим экземпляром.</summary>
    public BaseMeasurement DeepCopy()
    {
        var copy = (BaseMeasurement)MemberwiseClone();
        copy._instrument = new Instrument(_instrument);
        copy.Number = NextNumber();
        return copy;
    }

    /// <summary>Меняет общую станцию: изменение видят все измерения этой станции.</summary>
    public void RenameStation(string code) => _station.Rename(code);

    /// <summary>Меняет собственный прибор. Возвращает this, чтобы вызовы можно было сцеплять.</summary>
    public BaseMeasurement CalibrateInstrument(double accuracy)
    {
        _instrument.Accuracy = accuracy;
        return this;
    }

    /// <summary>Передаёт текущий объект другому объекту.</summary>
    public void SendTo(GroundStation station) => station.Receive(this);

    /// <summary>Порядок по времени измерения (метки ISO 8601 сравниваются как строки).</summary>
    public int CompareTo(BaseMeasurement? other) =>
        other is null ? 1 : string.CompareOrdinal(Timestamp, other.Timestamp);

    // Сравнение по содержимому: одинаковый тип, время, координаты и значение
    public override bool Equals(object? obj) =>
        obj is BaseMeasurement other
        && GetType() == other.GetType()
        && Timestamp == other.Timestamp
        && Latitude == other.Latitude
        && Longitude == other.Longitude
        && Value == other.Value;

    // == и != перегружаются только парой и строятся поверх Equals.
    // Проверка на null через is null не вызывает оператор == и не даёт рекурсии.
    public static bool operator ==(BaseMeasurement? left, BaseMeasurement? right) =>
        left is null ? right is null : left.Equals(right);

    public static bool operator !=(BaseMeasurement? left, BaseMeasurement? right) =>
        !(left == right);

    public override int GetHashCode() =>
        HashCode.Combine(GetType(), Timestamp, Latitude, Longitude, Value);

    // Общая часть описания: нужна наследникам, остальному коду не нужна
    protected string Header() => $"#{Number} {Parameter} = {Value} {Unit}";
}
