namespace Atmosphere;

public class StreamFullException : CapacityExceededException
{
    public StreamFullException(string satelliteName, int capacity)
        : base($"поток {satelliteName} переполнен (максимум {capacity} пакетов)")
    {
    }
}
