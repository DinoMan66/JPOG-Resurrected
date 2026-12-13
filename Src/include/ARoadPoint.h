// ARoadPoint (SimJP.exe): a point of the road network.
#ifndef AROADPOINT_H
#define AROADPOINT_H
#define TNODELIST_NO_DTOR
#include "TObject.h"
#include "TNodeList.h"

class AVisitorTemptation;

using Toshi::TClass;
using Toshi::TObject;

class ARoadSegmentRefNode;

#include "AUnitBuilding.h"

class ARoadIntersection : public AVisitorTemptation
{
public:
    void f6157e0();

public:
    AVisitorTemptation& GetTemptation();

public:
    AVisitorTemptation const& GetTemptation() const;
};

class ARoadAddon
{
public:
    /* 0x00 */ unsigned char m_unk00[0x10];
    /* 0x10 */ signed char m_cType;
};

class ARoadPoint : public Toshi::TObject
{
    TOSHI_DECLARE_CLASS(ARoadPoint)

public:
    enum CONNECTION_FLAGS { };

    struct RoadPosition
    {
        short m_sX;
        short m_sY;
    };

private:
    void DeleteAllSegments();
public:
    void BuildDecals();
private:

    static int ms_iUpdateRenderPoints;

private:
    void ClearTemptationChanged();
    void GetSegmentDirection(signed char segment, Toshi::TVector2& direction);
    void GetSegmentNormal(signed char segment, Toshi::TVector2& direction);
    bool GetFlag(unsigned char flag);
    void SetFlag(unsigned char flag, bool set);
    void ClearFlag(unsigned char flag);
    void SetFlag(unsigned char flag);
public:
    int GetAddonIndex() const;
    ARoadIntersection* GetRoadIntersection() const;
    bool IsValid() const;
    const AVisitorTemptation* GetTemptation() const;
    bool IsIntersection() const;
    const RoadPosition& GetPosition() const;
    Toshi::TVector2 GetPosition2D() const;
    Toshi::TVector3 GetPosition3D() const;
    bool DoesConnectionExist(CONNECTION_FLAGS flags);
    Toshi::TNodeList<ARoadSegmentRefNode>& GetRoadSegmentList();
    int GetNumSegments() const;
    const Toshi::TNodeList<ARoadSegmentRefNode>& GetSegments() const;
    void Destroy();
    bool IsTemptatationChanged();
private:
    void RemoveAllBuildings();
public:
    static void __stdcall StartUpdateRenderPoints();
    void SafeDirtyTemptation();
    void SetTemptationChanged();
    bool DoesSatisfyDrive(unsigned char drive) const;
    void Draw();
    void StopJustBeingCleaned();
    void MakeClean();
    void MakeDirty();
    bool HasJustBeenCleaned() const;
    bool IsClean() const;
    bool IsDirty() const;
    void SetAttachmentBuilding(bool attachment);
    bool IsAttachmentBuilding() const;

    /* 0x04 */ unsigned char m_unk04[0xC];
    /* 0x10 */ Toshi::TNodeList<ARoadSegmentRefNode> m_oSegments;
    /* 0x20 */ RoadPosition m_oPosition;
    /* 0x24 */ ARoadIntersection* m_pIntersection;
    /* 0x28 */ unsigned char m_unk28[0x20];
    /* 0x48 */ ARoadAddon* m_pAddon;
    /* 0x4C */ unsigned char m_ucFlags;
    /* 0x4D */ unsigned char m_ucConnections;

public:
    int GetNumRoadNeighbours();
};

#endif
