// ATreeManager (SimJP.exe): the park's trees.
#ifndef ATREEMANAGER_H
#define ATREEMANAGER_H
#include "TObject.h"
#include "TTask.h"
#include "TCString.h"
#include "TNodeList.h"
#include "TQList.h"
#include "TVector.h"
#include "ATreeDistribution.h"
#include "AUnit.h"

namespace Toshi
{
class TGFXFileInstanceObject;
class TLightingNode;
class TScene;
}

extern Toshi::TLightingNode* g_85027c;
extern unsigned short g_8b2b30;     // the bits of a cache square number; the others hold its state

using Toshi::TClass;
using Toshi::TObject;

class AGeom;
class ATreeInstance;

class ATreeManager : public Toshi::TTask
{
    TOSHI_DECLARE_CLASS(ATreeManager)

public:
    ATreeManager();
    virtual ~ATreeManager();

public:
    enum TREEGROUP
    {
        NUM_TREEGROUPS = 3,
        TREEGROUP_NONE = 4              // name: caller (GetTreeGroupEnum returns it for an unknown name)
    };

    // names: caller (PlaceTrees sets s_uiPaleoTree or s_uiModernTree)
    enum TREETYPE
    {
        TREETYPE_PALEO,
        TREETYPE_MODERN
    };
    enum TREEANIMATIONTYPE { };

    class ATreeRegionsPreview;

    // One tree of the terrain, in the list of its cache square or in a list of free ones.
    class ATreeNode : public Toshi::TQList<ATreeNode>::TNode
    {
    public:
        ATreeNode()
            : m_oPosition(Toshi::TVector3::VEC_ZERO), m_oRotation(Toshi::TQuaternion::IDENTITY)
        {
            m_fUnk24 = 1.0f;
            m_ucUnk28 = 0;
            m_ucTree = 0;
        }

        /* 0x08 */ Toshi::TVector3 m_oPosition;
        /* 0x14 */ Toshi::TQuaternion m_oRotation;
        /* 0x24 */ float m_fUnk24;
        /* 0x28 */ unsigned char m_ucUnk28;
        /* 0x29 */ unsigned char m_ucTree;                  // which tree model; bit 7 is a flag that ResetInvalidColour clears
    };

    // A square of the terrain whose trees are burning. name: guess (BurnTrees fills it)
    struct BurningSquare : public Toshi::TNodeList<BurningSquare>::TNode
    {
        /* 0x0C */ unsigned short m_usX;
        /* 0x0E */ unsigned short m_usZ;
        /* 0x10 */ int m_unk10;
    };

    // A square of the terrain whose trees move (ApplyAnimation fills it). name: guess
    struct AnimatedSquare : public Toshi::TNodeList<AnimatedSquare>::TNode
    {
        /* 0x0C */ unsigned short m_usX;
        /* 0x0E */ unsigned short m_usZ;
        /* 0x10 */ float m_fTime;
        /* 0x14 */ float m_fEndTime;                         // names: guess (ApplyAnimation)
        /* 0x18 */ unsigned char m_unk18[0x5C];
        /* 0x74 */ TREEANIMATIONTYPE m_eType;
    };

    // A dinosaur that waits until UpdateDinos counts the trees around it. name: guess
    struct QueuedDino : public Toshi::TNodeList<QueuedDino>::TNode
    {
        /* 0x0C */ Toshi::TManagedPtr<AUnitProxy> m_oUnit;
    };

    // The trees that belong to one building. name: guess (AddBuildingTrees fills it)
    struct BuildingTrees : public Toshi::TNodeList<BuildingTrees>::TNode
    {
        BuildingTrees()
        {
            m_pTrees = 0;
        }

        /* 0x0C */ Toshi::TQList<ATreeNode>* m_pTrees;
    };

    // The terrain square that a cache entry holds. name: guess (ResetCachePos compares both numbers with the square)
    struct CacheSquare
    {
        void Set(unsigned short x, unsigned short z);
        void SetState(int state);
        unsigned short GetX()
        {
            return m_usX & g_8b2b30;
        }
        unsigned short GetZ()
        {
            return m_usZ & g_8b2b30;
        }

        /* 0x00 */ unsigned short m_usX;
        /* 0x02 */ unsigned short m_usZ;
    };

    // The drawable form of a tree model (ReinitTreeFadeDists goes through both to the instance).
    struct TreeModel
    {
        struct Unk00
        {
            /* 0x00 */ unsigned char m_unk00[0xC];
            /* 0x0C */ Toshi::TGFXFileInstanceObject* m_pInstance;
        };

        /* 0x00 */ Unk00* m_pUnk00;
    };

    static float sm_fDefaultChanceOfAppearingHigh;
    static float sm_fDefaultChanceOfTreesOnFlatGround;
    static float sm_fDefaultChanceOfTreesOnSteepGround;
    static float sm_fDefaultChanceOfTreesOutsideClump;
    static float sm_fDefaultNoise;
    static int sm_iDefaultClumpingDist;
    static int sm_iDefaultNoOfClumpingPoints;

    // TTask's virtual functions
    virtual bool Create();
    virtual void OnActivate();
    virtual void OnDeactivate();

protected:
    virtual bool OnUpdate(float deltaTime);

public:
    void PlaceTrees(unsigned int x, unsigned int z, TREETYPE type);
    void ApplyAnimation(unsigned int x, unsigned int z, TREEANIMATIONTYPE type, float time, const Toshi::TVector3& position, const Toshi::TVector3& direction, float unk);
    __declspec(dllexport) static Toshi::TLightingNode* GetLightingNode()
    {
        return g_85027c;
    }

private:
    void FillType2Cache(unsigned int first, unsigned short a, unsigned short b);
    void RenderCollisionBoxes(int a, int b, int c, int d);
    void SetAllVisibleTo(Toshi::TQList<ATreeNode>* list, unsigned int count, bool visible);
    void CheckVis(Toshi::TQList<ATreeNode>* list, unsigned int a, unsigned int b);
    void ResetVisibleTrees();
    void RenderTreeList(Toshi::TQList<ATreeNode>& trees);

private:
    /* 0x024 */ ATreeDistribution m_oDistribution;
    /* 0x074 */ int m_unk74;
    /* 0x078 */ Toshi::TCString* m_pTreeNames;                                  // 16 of them
    /* 0x07C */ Toshi::TCString* m_pUnk7C;
    /* 0x080 */ Toshi::TCString* m_pGroupNames;
    /* 0x084 */ unsigned char m_aucGroupSizes[4];
    /* 0x088 */ unsigned char* m_apGroupTrees[NUM_TREEGROUPS];
    /* 0x094 */ float* m_unk94;                                                 // CreateTreeData makes 16 of them, one for each tree model
    /* 0x098 */ float* m_unk98;                                                 // the same
    /* 0x09C */ Toshi::TVector4* m_unk9C;                                       // four floats for each tree model
    /* 0x0A0 */ Toshi::TVector4* m_unkA0;
    /* 0x0A4 */ Toshi::TQList<ATreeNode>* m_pType1Cache;
    /* 0x0A8 */ Toshi::TQList<ATreeNode>* m_pType2Cache;
    /* 0x0AC */ Toshi::TQList<ATreeNode> m_oFreeType1Trees;
    /* 0x0B4 */ ATreeNode* m_pType1Trees;
    /* 0x0B8 */ Toshi::TQList<ATreeNode>* m_pFreeType2Trees;                    // one list for each tree model
    /* 0x0BC */ TreeModel** m_ppTreeModels;
    /* 0x0C0 */ int m_iCacheShift;
    /* 0x0C4 */ unsigned int m_uiCacheMask;
    /* 0x0C8 */ CacheSquare* m_pType1Squares;
    /* 0x0CC */ CacheSquare* m_pType2Squares;
    /* 0x0D0 */ unsigned char* m_pSteepness;
    /* 0x0D4 */ int m_iSteepnessWidth;
    /* 0x0D8 */ int m_iInvalidX;
    /* 0x0DC */ int m_iInvalidZ;
    /* 0x0E0 */ unsigned char* m_pDensity;
    /* 0x0E4 */ int m_iDensityWidth;
    /* 0x0E8 */ int m_iDensitySize;
    /* 0x0EC */ unsigned int m_uiDensityCentre;          // names: guess; what a tree adds to its own square of m_pDensity, the four beside it and the corners
    /* 0x0F0 */ unsigned int m_uiDensitySide;
    /* 0x0F4 */ unsigned int m_uiDensityCorner;
    /* 0x0F8 */ unsigned char m_unkF8[0x60];
    /* 0x158 */ unsigned int m_uiNumPlanes;         // name: caller (Render)
    /* 0x15C */ unsigned short m_usNumCacheSquares;
    /* 0x15E */ unsigned short m_usUnk15E;
    /* 0x160 */ unsigned short m_usCacheWidth;
    /* 0x162 */ unsigned short m_usUnk162;
    /* 0x164 */ Toshi::TQuaternion m_oDefaultRotation;                          // name: caller (CreateTreeNodeFromGroup)
    /* 0x174 */ float m_unk174;
    /* 0x178 */ float m_unk178;
    /* 0x17C */ Toshi::TNodeList<AnimatedSquare> m_oAnimatedSquares;            // names: guess (ApplyAnimation)
    /* 0x18C */ Toshi::TNodeList<AnimatedSquare> m_oFreeAnimatedSquares;
    /* 0x19C */ Toshi::TNodeList<QueuedDino> m_oQueuedDinos;                    // names: guess (UpdateDinos)
    /* 0x1AC */ Toshi::TNodeList<QueuedDino> m_oFreeQueuedDinos;
    /* 0x1BC */ unsigned char m_unk1BC[0x804];
    /* 0x9C0 */ unsigned short* m_pVisibleSquares;
    /* 0x9C4 */ int m_unk9C4;
    /* 0x9C8 */ int m_iNumVisibleSquares;
    /* 0x9CC */ unsigned char m_unk9CC[0x8];
    /* 0x9D4 */ float m_unk9D4;
    /* 0x9D8 */ float m_unk9D8;
    /* 0x9DC */ float m_unk9DC;
    /* 0x9E0 */ float m_unk9E0;
    /* 0x9E4 */ float m_unk9E4;
    /* 0x9E8 */ int m_iRegionMinX;
    /* 0x9EC */ int m_iRegionMinZ;
    /* 0x9F0 */ int m_iRegionMaxX;
    /* 0x9F4 */ int m_iRegionMaxZ;
    /* 0x9F8 */ int m_iRegionX;
    /* 0x9FC */ int m_iRegionZ;
    /* 0xA00 */ int m_unkA00;
    /* 0xA04 */ unsigned char m_unkA04[0x8];
    /* 0xA0C */ ATreeNode* m_pRegionTree;                                       // name: guess (GetNextType1PointInRegion: the tree it returned)
    /* 0xA10 */ Toshi::TQList<ATreeNode>::Iterator m_oRegionTrees;              // name: guess (the next tree of the cache square)
    /* 0xA14 */ Toshi::TNodeList<BurningSquare> m_oBurningSquares;
    /* 0xA24 */ Toshi::TNodeList<BurningSquare> m_oFreeBurningSquares;
    /* 0xA34 */ Toshi::TNodeList<BuildingTrees> m_oBuildingTrees;
    /* 0xA44 */ Toshi::TNodeList<BuildingTrees> m_oFreeBuildingTrees;
    /* 0xA54 */ Toshi::TScene* m_pScene;                                        // name: caller (RenderTreeList draws into it)
    /* 0xA58 */ unsigned char m_unkA58[0x200];
    /* 0xC58 */ float m_afSin[64];
    /* 0xD58 */ float m_afCos[64];

public:
    void RenderScene(Toshi::TScene &);

public:
    bool Initialise();
    bool GetType1PointInRegion(int, int, int, int, Toshi::TVector3 &);
    TREEGROUP GetTreeGroupEnum(Toshi::TCString const &);
    ATreeNode * CreateTreeNodeFromGroup(TREEGROUP, unsigned int, Toshi::TVector3 const &);
    ATreeNode * CreateTreeNodeByTreeName(Toshi::TCString const &, Toshi::TVector3 const &);
    bool Destroy();

private:
    void CreateSteepnessBuffer();
    void CreateDensityBuffer();
    void InitializeSteepnessBuffer();

private:
    ATreeNode * CreateTree(Toshi::TCString const &);

private:
    void QuickRotateQuatAroundPOSZPackedAngle(Toshi::TQuaternion &, signed char);
    void PlayTreeKnockSound(ATreeNode &);

public:
    void RemoveTrees(unsigned int x, unsigned int z);
    void ReduceDensity(unsigned int, unsigned int, unsigned int);
    void IncreaseEntireDensity(unsigned int, bool);
    void BurnTrees(unsigned int, unsigned int);
    Toshi::TQList<ATreeNode> & GetType1InUISquare(int, int);
    void ResetCacheRegion(unsigned int, unsigned int, unsigned int, unsigned int, bool);
    int GetVisibleTreeCount();
    void AddBuildingTrees(Toshi::TQList<ATreeNode> &);
    void RemoveBuildingTrees(Toshi::TQList<ATreeNode> &);

public:
    static void __stdcall GenererateTreeRegions(ATreeManager *, unsigned int, int, int, ATreeRegionsPreview *, int, int, float, float, float, float, float);
    bool GetNextType1PointInRegion(Toshi::TVector3 &);
    void ResetCachePos(unsigned int, unsigned int, bool);
    void CalcSteepness(unsigned int, unsigned int);

private:
    void CreateTreeData();
    void InitializeDensityBuffer();
    void QuickRotateQuatAroundPOSZSinCos(Toshi::TQuaternion &, float, float);

private:
    void EmptyCache(unsigned int);

public:
    void ReinitTreeFadeDists();
    void ResetEntireCache();
    void ResetInvalidColour();

public:
    void ReduceEntireDensity(unsigned int amount, bool resetCache);

private:
    void FillType1Cache(unsigned int, unsigned short, unsigned short);

private:
    void FillCache(unsigned int x, unsigned int z, unsigned int index);

public:
    void Render(Toshi::TPlane*, unsigned int);
};

#endif
