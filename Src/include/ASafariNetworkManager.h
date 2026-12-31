// ASafariNetworkManager (SimJP.exe): the manager of the safari track networks.
#ifndef ASAFARINETWORKMANAGER_H
#define ASAFARINETWORKMANAGER_H
#include "TObject.h"
#include "TManagedPtr.h"
#include "TNodeList.h"
#include "TVector.h"
class AUnitComponent;

class ASafariNetwork;
class AUnitProxy;

namespace Toshi
{
class TVector2;
}

using Toshi::TClass;
using Toshi::TObject;

// A safari component in the manager's list
class ASafariComponentNode : public Toshi::TNodeList<ASafariComponentNode>::TNode
{
public:
    ASafariComponentNode() : m_pComponent(0) {}
    ~ASafariComponentNode() {}

    /* 0x0C */ AUnitComponent* m_pComponent;
};

// A network in the manager's list
class ASafariNetworkNode : public Toshi::TNodeList<ASafariNetworkNode>::TNode
{
public:
    ASafariNetworkNode() : m_pNetwork(0) {}
    virtual ~ASafariNetworkNode();
    virtual void Delete();      // name: guess (TObject has the same slot)

    /* 0x10 */ ASafariNetwork* m_pNetwork;
};

// The network a gate belongs to
class ASafariGateReference : public Toshi::TNodeList<ASafariGateReference>::TNode
{
public:
    ASafariGateReference() : m_pNetwork(0) {}
    ~ASafariGateReference() {}

    /* 0x0C */ Toshi::TVector2 m_oPosition;
    /* 0x14 */ ASafariNetwork* m_pNetwork;
};

class ASafariNetworkManager : public Toshi::TObject
{
    TOSHI_DECLARE_CLASS(ASafariNetworkManager)

public:
    virtual ~ASafariNetworkManager();
    ASafariNetworkManager();

public:
    void SwitchUserControlledState(class AUnitComponent* component);
    bool Create();

private:
    ASafariNetwork* FindGateOwner(Toshi::TVector2 const&);

public:
    bool CanDemolishGate(Toshi::TVector2 const&);

private:
    /* 0x04 */ Toshi::TNodeList<ASafariNetworkNode> m_oNetworks;
    /* 0x14 */ Toshi::TNodeList<ASafariNetworkNode> m_oFreeNetworks;           // name: guess
    /* 0x24 */ Toshi::TNodeList<ASafariComponentNode> m_oSafariComponents;    // name: caller (AddSafariComponentReference)
    /* 0x34 */ Toshi::TNodeList<ASafariGateReference> m_oGates;

public:
    void AddSafariComponentReference(AUnitComponent *);
    void RemoveSafariComponentReference(AUnitComponent *);

public:
    ASafariNetwork * CreateNetwork();

public:
    void RefreshTerrainFlags();
    void RemoveOwnersReferencedGates(ASafariNetwork *);

public:
    void RemoveNetwork(ASafariNetwork *);
    Toshi::TManagedPtr<AUnitProxy> GetFirstAvailableSafariJeep();
    void RemoveRoadDecal(unsigned int, unsigned int);
private:
    bool IsOccupiedByMultipleNetworks(unsigned int, unsigned int);
public:
    ASafariNetwork* GetNetworkFromPosition(unsigned int, unsigned int, bool);

private:
    void ReferenceGate(Toshi::TVector2 const &, ASafariNetwork *);

public:
    void RemoveReferencedGate(Toshi::TVector2 const &, ASafariNetwork *);

public:
    bool CanPlaceGate(unsigned int, unsigned int, Toshi::TVector2);

public:
    Toshi::TVector2 PlaceGate(unsigned int x, unsigned int z);
};

#endif
