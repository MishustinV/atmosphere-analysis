namespace Atmosphere;

public class PacketFullException : CapacityExceededException
{
    public PacketFullException(string packetId, int capacity)
        : base($"пакет {packetId} переполнен (максимум {capacity})")
    {
    }
}
