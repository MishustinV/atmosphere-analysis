namespace Atmosphere;

/// <summary>Прибор, которым сделано измерение.</summary>
public class Instrument
{
    public string Name { get; }
    public double Accuracy { get; set; }

    public Instrument(string name, double accuracy)
    {
        Name = name;
        Accuracy = accuracy;
    }

    /// <summary>Конструктор копирования: тот же приём, что в Java.</summary>
    public Instrument(Instrument other) : this(other.Name, other.Accuracy)
    {
    }
}
