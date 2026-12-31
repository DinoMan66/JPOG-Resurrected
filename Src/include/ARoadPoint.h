// ARoadPoint (SimJP.exe): a point of the road network.
#ifndef AROADPOINT_H
#define AROADPOINT_H
#define TNODELIST_NO_DTOR
#include "TObject.h"
#include "TNodeList.h"

class ARoadSegment;
class AVisitorTemptation;

using Toshi::TClass;
using Toshi::TObject;

struct AInstanceNode;

#include "AUnitBuilding.h"
#include "ARoadAddonType.h"
#include "ARoadSegment.h"

class AKinematicsObstructionArray;
class AVisitorTemptationRef;

class __declspec(dllexport) ARoadIntersection : public AVisitorTemptation
{
public:
    ARoadIntersection();
    ~ARoadIntersection();
    void RemoveAllBuildings();
    void CheckForDestroyedBuildings();
    int GetNumBuildings()
    {
        if (m_iNumBuildings > 0)
            CheckForDestroyedBuildings();
        return m_iNumBuildings;
    }
    AUnitBuilding* GetBuilding(int index);
    AKinematicsObstructionArray* GetKinematicsObstructionArray()
    {
        if (m_iNumBuildings > 0)
            return GetKinematicsObstructionArrayFromBuildings();
        return 0;
    }
    bool AddEffect(const AVisitorTemptation& temptation, float unused);

private:
    AKinematicsObstructionArray* GetKinematicsObstructionArrayFromBuildings();

    /* 0x0C */ Toshi::TManagedPtr<AUnitProxy> m_aBuildings[4];
    /* 0x1C */ int m_iNumBuildings;

public:
    AVisitorTemptation& GetTemptation();

public:
    AVisitorTemptation const& GetTemptation() const;
    void GetDecisionTemptations(const class ARoadPoint& point, AVisitorTemptationRef* const left, int& numLeft, AVisitorTemptationRef* const right, int& numRight);

public:
    void AddBuilding(AUnitBuilding *);
    bool RemoveBuilding(AUnitBuilding *);
    bool RemoveBuilding(int);
};

// One road segment in the list of a road point.
class ARoadSegmentRefNode : public Toshi::TNodeList<ARoadSegmentRefNode>::TNode
{
public:
    ARoadSegmentRefNode(ARoadSegment* segment) : m_pSegment(segment) {}
    ~ARoadSegmentRefNode()
    {
        m_pSegment = 0;
    }

    /* 0x0C */ Toshi::TManagedPtr<ARoadSegment> m_pSegment;
};

class ARoadPoint : public Toshi::TNodeList<ARoadPoint>::TNode, public Toshi::TObject
{
    TOSHI_DECLARE_CLASS(ARoadPoint)

public:
    enum CONNECTION_FLAGS { };

    // The model that stands next to the point: a lamp, a bin, a bench.
    class ARoadAddonNode : public Toshi::TNodeList<ARoadAddonNode>::TNode
    {
    public:
        ARoadAddonNode() : m_pInstance(0), m_cType(-1) {}
        ~ARoadAddonNode() {}

        /* 0x0C */ AInstanceNode* m_pInstance;
        /* 0x10 */ signed char m_cType;
        /* 0x11 */ unsigned char m_ucParticle;         // name: caller (ClearAddonPiece gives it back to the lens flares)
    };

    static bool __stdcall ShouldAnyRoadPointsBeDirty();

    struct RoadPosition
    {
        short m_sX;
        short m_sY;
    };

public:
    ARoadPoint(int x, int y);
    virtual ~ARoadPoint();
protected:
    ARoadPoint();
private:
    void DeleteAllSegments();
public:
    void BuildDecals();
private:

    static Toshi::TNodeList<ARoadAddonNode> m_aoVisibleAddons[];      // two lists, m_iActiveVisibleList says which is being filled
    static Toshi::TNodeList<ARoadAddonNode> m_oFreeNodes;
    static int m_iActiveVisibleList;

private:
    void ClearTemptationChanged();
    void GetSegmentDirection(signed char segment, Toshi::TVector2& direction);
    void GetSegmentNormal(signed char segment, Toshi::TVector2& direction);
    bool GetFlag(unsigned char flag);
    void SetFlag(unsigned char flag, bool set);
    void ClearFlag(unsigned char flag);
    void SetFlag(unsigned char flag);
public:
    // In-class inline: the original never calls it out of line.
    __declspec(dllexport) int GetAddonIndex() const
    {
        if (m_pAddon != 0)
        {
            return m_pAddon->m_cType;
        }
        return -1;
    }
    ARoadIntersection* GetRoadIntersection() const;
    bool IsValid() const;
    // In-class inline: the original never calls it out of line.
    __declspec(dllexport) const AVisitorTemptation* GetTemptation() const
    {
        if (m_pIntersection != 0)
        {
            return m_pIntersection;
        }
        return 0;
    }
    __declspec(dllexport) bool IsIntersection() const { return m_pIntersection != 0; }
    // In-class inline: the original never calls it out of line.
    __declspec(dllexport) const RoadPosition& GetPosition() const
    {
        return m_oPosition;
    }
    Toshi::TVector2 GetPosition2D() const;
    Toshi::TVector3 GetPosition3D() const;
    bool DoesConnectionExist(CONNECTION_FLAGS flags);
    Toshi::TNodeList<ARoadSegmentRefNode>& GetRoadSegmentList();
    // In-class inline: the original never calls it out of line.
    __declspec(dllexport) int GetNumSegments() const
    {
        return m_oSegments.Count();
    }
    const Toshi::TNodeList<ARoadSegmentRefNode>& GetSegments() const;
    void Destroy();
    bool IsTemptatationChanged();
    void AddBuilding(AUnitBuilding* building, bool flag);
    void RemoveBuilding(AUnitBuilding& building);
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

    /* 0x10 */ Toshi::TNodeList<ARoadSegmentRefNode> m_oSegments;
    /* 0x20 */ RoadPosition m_oPosition;
    /* 0x24 */ ARoadIntersection* m_pIntersection;
    /* 0x28 */ Toshi::TTerrainDecal* m_unk28;
    /* 0x2C */ Toshi::TTerrainDecal* m_pSelectionDecal;                 // name: caller (SetSelectionNone destroys it)
    /* 0x30 */ Toshi::TTerrainDecal* m_unk30;
    /* 0x34 */ Toshi::TTerrainDecal* m_unk34;
    /* 0x38 */ Toshi::TTerrainDecal* m_unk38;
    /* 0x3C */ Toshi::TTerrainDecal* m_unk3C;
    /* 0x40 */ Toshi::TTerrainDecal* m_unk40;
    /* 0x44 */ Toshi::TTerrainDecal* m_unk44;
    /* 0x48 */ ARoadAddonNode* m_pAddon;
    /* 0x4C */ unsigned char m_ucFlags;
    /* 0x4D */ unsigned char m_ucConnections;

public:
    int GetNumRoadNeighbours();

private:
    void AddIntersectionIfNeeded(bool force);

public:
    __declspec(dllexport) int GetNumBuildings() const
    {
        if (m_pIntersection)
        {
            return m_pIntersection->GetNumBuildings();
        }
        return 0;
    }
    AKinematicsObstructionArray* GetKinematicsObstructionArray() const;
    bool IsLinkedToBuilding(unsigned int uid) const;

private:
    void CheckRemoveCausesEmpty();

public:
    void GetDecisionTemptations(AVisitorTemptationRef* const left, int& numLeft, AVisitorTemptationRef* const right, int& numRight) const;

public:
    ARoadSegment * GetRandomNonFullSegment(ARoadSegment const *, bool) const;

public:
    void SetAutomaticAddonPiece();
    void DetermineAddonPosition(int *const, Toshi::TVector3 &, ARoadAddonType::PositionStyle &);

private:
    void CreateAddonPiece(int, int const *const, Toshi::TVector3 const &, AInstanceNode *);
    void SetAddonPosition(int const *const, Toshi::TVector3 const &);
    unsigned char GetBuildingDir(AUnitBuilding *);
    bool IsBinOnRoadPoint() const;
    void SetLights(Toshi::TLightingNode *, Toshi::TLightingNode *);

public:
    bool IsConnected(ARoadPoint *) const;
    ARoadSegment * GetRandomSegment(ARoadPoint const *) const;
    ARoadSegment * GetOtherSegment(ARoadSegment const &) const;
    ARoadSegment * GetSegmentForRoadPoint(ARoadPoint const *) const;
    void SetToSafariPoint();
    static bool __stdcall ShouldAllExistingRoadPointsBeDirty();
    void ConvertOffsetToPosition(int const *const, Toshi::TVector3 &);
    void SetSelectionNone();

private:
    void GetHighestTemptations(AVisitorTemptation &);
    void GetHighestRoadTemptations(AVisitorTemptation &);
    void GetHighestBuildingTemptations(AVisitorTemptation &);
    void MarkNeighboursAsChanged();
    unsigned char GetSegmentDir(ARoadSegment *);
    bool RemoveEmptySelf();
    int GetDistToBin(int, ARoadPoint const *) const;

public:
    Toshi::TGFXFileInstanceObject * GetAddonObject();
    void SetAddonPiece(int, AInstanceNode *);
    void UpdateAddonPosition();
    void ClearAddonPiece();
    void DetermineCurrentAddonActualPosition(Toshi::TVector3 &, Toshi::TVector3 &);
    static void __stdcall EndUpdateRenderPoints();
    ARoadAddonType * GetAddonType();
    static void __stdcall DestroyAllAddonModels();

private:
    void RemoveIntersectionIfNotNeeded();

public:
    bool RemoveSegments();
    bool AddSegment(ARoadSegment *, bool);
    void RemoveSegment(ARoadSegment *, bool);

public:
    void RenderAddon();

public:
    bool ProcessTemptations();
};

#endif
