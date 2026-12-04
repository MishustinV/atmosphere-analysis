using System;

namespace Atmosphere;

/// <summary>
/// Центр тревог. Работает с объектами только через контракт IAlertable
/// и не знает, какие классы его реализуют.
/// </summary>
public class AlertCenter
{
    public int RaisedCount { get; private set; }

    /// <summary>Через интерфейс: что за объект перед нами, не важно.</summary>
    public void Process(IAlertable source)
    {
        if (source.NeedsAlert)
        {
            RaisedCount++;
            Console.WriteLine($"ТРЕВОГА: {source.AlertText}");
        }
        else
        {
            Console.WriteLine("Тревога не нужна");
        }
    }

    /// <summary>
    /// Проверка типа во время выполнения: тревогу можно поднять только по тому,
    /// что реализует IAlertable.
    /// </summary>
    /// <returns>false, если объект этого контракта не выполняет.</returns>
    public bool TryProcess(BaseMeasurement measurement)
    {
        if (measurement is IAlertable alertable)
        {
            Process(alertable);
            return true;
        }

        Console.WriteLine($"#{measurement.Number}: тревоги по этому измерению не подаются");
        return false;
    }
}
