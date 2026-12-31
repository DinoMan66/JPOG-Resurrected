// AInteriorNetworkNames (SimJP.exe): the kinds of interior path networks.
#ifndef AINTERIORNETWORKNAMES_H
#define AINTERIORNETWORKNAMES_H

class AInteriorNetworkNames
{
public:
    enum NetworkTypes { };

    AInteriorNetworkNames() {}
    ~AInteriorNetworkNames() {}

    static NetworkTypes __stdcall GetType(const char* name);        // name: guess (0x622c20)
    static const char* __stdcall GetName(NetworkTypes type);        // name: guess (0x222c70)
};

#endif
