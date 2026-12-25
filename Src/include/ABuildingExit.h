// ABuildingExit (SimJP.exe): a doorway of a building and its road connection.
#ifndef ABUILDINGEXIT_H
#define ABUILDINGEXIT_H
#include "TObject.h"
#include "TNodeList.h"
#include "TPString.h"
#include "AInteriorNetworkNames.h"
#include "TVector.h"

class ARoadPoint;
class ASafariPoint;
class AUnitBuilding;

using Toshi::TClass;
using Toshi::TObject;

class AInteriorPath;

// Connects an exit to a path inside the building. Its class is only known from the exported signatures.


class AInteriorLink : public Toshi::TNodeList<AInteriorLink>::TNode
{
public:
    // declared: the original deletes links through a scalar deleting destructor (ABuildingExit::~ABuildingExit)
    AInteriorLink(int network, int path) : m_iNetwork(network), m_iPath(path) {}
    ~AInteriorLink() {}
    AInteriorPath* f4e2ed0(AUnitBuilding& building);

    /* 0x0C */ int m_iNetwork;                 // name: caller (GetInteriorLinkForNetwork)
    /* 0x10 */ int m_iPath;                    // name: caller (GetInteriorLinkForNetworkPath)
};

class PProperties;

class ABuildingExit : public Toshi::TObject
{
    TOSHI_DECLARE_CLASS(ABuildingExit)

public:
    ABuildingExit();
    virtual ~ABuildingExit();
    void AddInteriorLink(AInteriorLink* link);
    static void __stdcall AddTypeFlags(Toshi::TPCString& name, int& flags);

public:
    void GetRoadPosition(Toshi::TVector2& position);
    void SetFlags(int flags);
    // In-class inline: the original never calls it out of line.
    __declspec(dllexport) bool DoesHaveAnyInteriorLinks() const
    {
        return m_oInteriorLinks.Count() > 0;
    }
    // In-class inline: the original never calls it out of line.
    __declspec(dllexport) const bool IsFlagSafariRest() const
    {
        return (m_iFlags & 0x20) != 0;
    }
    const bool IsFlagSafariEnd() const;
    const bool IsFlagSafariStart() const;
    const bool IsFlagMarker() const;
    const bool IsFlagSnapToStart() const;
    const bool IsFlagInteriorOnly() const;
    const int GetFlags() const;
    // In-class inline: the original never calls it out of line.
    __declspec(dllexport) ASafariPoint* GetSafariPoint() const
    {
        return m_pSafariPoint;
    }
    __declspec(dllexport) ARoadPoint* GetRoadPoint() const
    {
        return m_pRoadPoint;
    }
    const Toshi::TVector3& GetDirection() const;
    const Toshi::TVector3& GetPosition() const;
    void SetSafariPoint(AUnitBuilding* building, ASafariPoint* point);
    void SetRoadPoint(AUnitBuilding* building, ARoadPoint* roadPoint, bool flag);
    const bool IsNormalRoadPoint() const;
    const bool IsSafariRoadPoint() const;

private:
    friend class AUnitBuilding;
    /* 0x04 */ Toshi::TVector3 m_oPosition;
    /* 0x10 */ Toshi::TVector3 m_oDirection;
    /* 0x1C */ ARoadPoint* m_pRoadPoint;
    /* 0x20 */ ASafariPoint* m_pSafariPoint;
    /* 0x24 */ int m_iFlags;
    /* 0x28 */ int m_iRoadX;
    /* 0x2C */ int m_iRoadY;
    /* 0x30 */ Toshi::TNodeList<AInteriorLink> m_oInteriorLinks;

public:
    void SetPosition(const Toshi::TVector3& position, const Toshi::TVector3& direction);

public:
    AInteriorLink * GetInteriorLinkForNetwork(AUnitBuilding &, AInteriorNetworkNames::NetworkTypes, int);
    AInteriorLink * GetInteriorLinkForNetworkPath(AUnitBuilding &, AInteriorNetworkNames::NetworkTypes, int);

public:
    static void __stdcall AddOptionalFlags(Toshi::TPCString& name, int& flags);

public:
    void Create(AUnitBuilding& building, int index, const PProperties* properties);
};

#endif
