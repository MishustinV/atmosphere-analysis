namespace Atmosphere;

/// <summary>
/// Контракт «по этому измерению подаётся тревога».
/// По регламенту (условно) тревоги подают по температуре и давлению,
/// влажность только записывается, поэтому в BaseMeasurement этому контракту не место.
/// </summary>
public interface IAlertable
{
    bool NeedsAlert { get; }
    string AlertText { get; }
}
