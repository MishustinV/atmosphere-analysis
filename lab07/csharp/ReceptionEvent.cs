namespace Atmosphere;

/// <summary>
/// Событие приёма данных: вместо std::variant - абстрактная запись и наследники.
/// Компилятор C# не проверяет, что switch перебрал все варианты (в отличие от Java sealed
/// и от std::visit), поэтому в switch нужна ветка _.
/// </summary>
public abstract record ReceptionEvent;

public record PacketAccepted(string PacketId, int MeasurementCount) : ReceptionEvent;

public record PacketRejected(string PacketId, string Reason) : ReceptionEvent;

public record LinkLost(string Satellite, int LastNumber) : ReceptionEvent;
