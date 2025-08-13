#pragma once

using namespace SDK;

static void (*ServerReplicateActors)(void*) = decltype(ServerReplicateActors)(ImageBase(0x1023F60));

void (*TickFlushOG)(UNetDriver* Driver);
void TickFlushHook(UNetDriver* Driver)
{
    if (Driver && Driver->ReplicationDriver && Driver->ClientConnections.Num() > 0) {
        ServerReplicateActors(Driver->ReplicationDriver);
    }
    
    return TickFlushOG(Driver);
}

namespace Misc
{
    void HookAll()
    {
        
    }
}