// AWallManager (SimJP.exe): builds and draws the fences and walls of the park.
#ifndef AWALLMANAGER_H
#define AWALLMANAGER_H
#include "TVector.h"
#include "TObject.h"
#include "TPString.h"
#include "TQList.h"
#include "TNodeList.h"

using Toshi::TClass;
using Toshi::TObject;

class ASaveData;
namespace Toshi { class TFile; }

class AGeom;
class AWallUnitNode;
class AUnitFactoryUnitType;
class APrimWallManagerPlugin;

namespace Toshi
{
class TGFXFileInstanceObject;
class TScene;
template <class T> class TQList;
class TCString;
class TVector3;
}

enum eWallDirEnum { };
enum WALLTYPE { };

#include "AWallUnitNode.h"

class AParticles;

// The mesh of a square of 32 x 32 with the walls in it
class ARenderBuf                                                // name: guess, from SetRenderBufDirty
{
public:
    // One piece of the mesh. name: guess
    class Section : public Toshi::TNodeList<Section>::TNode
    {
    public:
        Section() : m_unk0C(0) {}
        ~Section();                                             // empty, but called

    private:
        /* 0x0C */ int m_unk0C;
    };

    // The sparks of an electric fence. name: guess (the destructor stops the particles)
    class Effect : public Toshi::TNodeList<Effect>::TNode
    {
    public:
        ~Effect();

    private:
        /* 0x0C */ AParticles* m_pParticles;
    };

    ARenderBuf() : m_unk20(false), m_unk24(1) {}
    static void __stdcall f5f12e0(int numSections, int numEffects);    // makes the free sections and effects
    static void __stdcall f5f1590();                            // empties a static list
    void f5f10c0();                                             // empties the lists
    void f5f1fd0(unsigned int first, unsigned int last);        // stores the two numbers

private:
    /* 0x00 */ Toshi::TNodeList<Section> m_oSections;
    /* 0x10 */ Toshi::TNodeList<Effect> m_oEffects;
    /* 0x20 */ bool m_unk20;
    /* 0x24 */ int m_unk24;
    /* 0x28 */ unsigned int m_unk28;
    /* 0x2C */ unsigned int m_unk2C;
};

class AWallManager;
extern bool g_850460;
extern Toshi::TScene* g_850464;
extern float g_8b2a00[];
extern AWallManager* g_850468;
extern bool g_8502b8;                       // true while the wall manager changes the flags of the terrain

class AUnit;
class AUnitBuilding;

class AWallManager;
extern AWallManager* g_8500a8;

class AWallManager : public Toshi::TObject
{
    friend class AGameController;
    TOSHI_DECLARE_CLASS(AWallManager)

public:
    // Goes over the walls of an area
    class AreaIterator
    {
    public:
        AreaIterator();
        AreaIterator(int left, int top, int right, int bottom, AWallManager* manager);
        ~AreaIterator();

    private:
        /* 0x00 */ AWallManager* m_pManager;
        /* 0x04 */ unsigned char m_unk04[0x10];
        /* 0x14 */ AWallUnitNode* m_pNode;                      // name: guess
        /* 0x18 */ int m_unk18;
        /* 0x1C */ int m_unk1C;
        /* 0x20 */ int m_unk20;
        /* 0x24 */ int m_iLeft;                                 // names: caller (the constructor)
        /* 0x28 */ int m_iTop;
        /* 0x2C */ int m_iRight;
        /* 0x30 */ int m_iBottom;
    };

    AWallManager();
    virtual ~AWallManager();
    void SetSelectedWall(AWallUnitNode* wall, int index);

public:
    enum WALLSIZE { };
    enum { NUM_WALL_MODELS = 18 };

public:
    __declspec(dllexport) Toshi::TGFXFileInstanceObject* GetWallModel(unsigned int model)
    {
        return m_apWallModels[model];
    }
    __declspec(dllexport) static bool UpgradeDone()
    {
        return g_850460;
    }
    __declspec(dllexport) static Toshi::TScene* GetScene()
    {
        return g_850464;
    }
    __declspec(dllexport) int GetNumWallsAllowed()
    {
        return m_iNumWallsAllowed;
    }
    __declspec(dllexport) int GetWallCount()
    {
        return m_iWallCount;
    }
    AWallUnitNode* GetWall(AUnit* unit);
    __declspec(dllexport) static float GetModelYRot(eWallDirEnum direction)
    {
        return g_8b2a00[direction];
    }
    __declspec(dllexport) const Toshi::TQList<AWallUnitNode>* GetPostList()
    {
        return m_pPostList;
    }
    __declspec(dllexport) int GetPostListTotalLength()
    {
        return m_iPostListTotalLength;
    }
    __declspec(dllexport) int GetPostListWidth()
    {
        return m_iPostListWidth;
    }
    __declspec(dllexport) void SetCurWallType(WALLSIZE size)
    {
        m_eCurWallSize = size;
    }
    __declspec(dllexport) WALLSIZE GetCurWallSize() const
    {
        return m_eCurWallSize;
    }
    __declspec(dllexport) static AWallManager* GetWallManager()
    {
        return g_850468;
    }
private:
    bool IsWallOn45DegAngle(unsigned int direction) const;
    void SetPostHeight(AWallUnitNode* post);
    void AddExit(unsigned int& exits, eWallDirEnum direction);
    WALLTYPE CalcTypeOfFence(eWallDirEnum direction, Toshi::TCString& name);
    WALLTYPE GetPostType(unsigned int exits, Toshi::TVector3& direction, Toshi::TCString& name);
    void ConvertEnumDirToVector(eWallDirEnum direction, Toshi::TVector3& vector);
    unsigned char RotateExitsFromTop(unsigned char exits, eWallDirEnum direction);
public:
    bool IsValidJoin(unsigned int exits, unsigned int newExits) const;
    void SetAllSizes(WALLSIZE size);
private:

    // The first of the four types of the current wall size. Inline helper: CalcTypeOfFence and GetPostType repeat it. name: guess
    int GetFirstWallType() const
    {
        int type = 0;
        switch (m_eCurWallSize)
        {
        case 0:
            type = 0;
            break;
        case 1:
            type = 4;
            break;
        case 2:
            type = 8;
            break;
        }
        return type;
    }

public:
    void ReinitWallFadeDists();
    void SafeDestroyAllPosts();
    void DestroyPost(AWallUnitNode* post, bool flag);
    AWallUnitNode* GetNextWall() const;
    AWallUnitNode* GetAddonAtPos(int x, int y) const;
    void ResetAllPostHeights();
public:
    void PrecacheModel(WALLTYPE type);
    const AGeom* GetCollisionGeom() const;
    void CheckIfValid();

private:
    // The first wall of a square, or the end of the wall list when the square has none. name: guess
    struct FirstWall
    {
        FirstWall() : m_pWall(0) {}
        ~FirstWall() {}

        /* 0x00 */ AWallUnitNode* m_pWall;
    };

    /* 0x04 */ Toshi::TQList<AWallUnitNode> m_oWallList;            // name: function (DestroyAllUnits)
    /* 0x0C */ FirstWall* m_pFirstWalls;                            // name: guess
    /* 0x10 */ int m_unk10;
    /* 0x14 */ unsigned int m_uiNumFirstWalls;                      // name: guess
    /* 0x18 */ Toshi::TQList<AWallUnitNode>* m_pPostList;
    /* 0x1C */ Toshi::TQList<AWallUnitNode> m_oFreeList;            // name: guess (DestroyAllUnits puts the nodes here)
    /* 0x24 */ AWallUnitNode* m_pNodes;
    /* 0x28 */ WALLSIZE m_eCurWallSize;
    /* 0x2C */ int m_aiBuildCost[3];                            // of the three wall sizes; name: string "BuildCost" (Create)
    /* 0x38 */ bool m_unk38;                                     // set by RecalcPost when a broken post is whole again
    /* 0x39 */ unsigned char m_unk39[3];
    /* 0x3C */ Toshi::TCString m_asWallSections[3];             // one for every wall size; name: guess (ReadSaveData)
    /* 0x54 */ int m_iPostListTotalLength;
    /* 0x58 */ int m_iPostListWidth;
    /* 0x5C */ int m_iPostListShift;                         // name: guess (Create)
    /* 0x60 */ unsigned char m_unk60[0x30];
    /* 0x90 */ AWallUnitNode* m_apSelectedWalls[8];     // name: function (SetSelectedWall)
    /* 0xB0 */ Toshi::TGFXFileInstanceObject* m_apWallModels[NUM_WALL_MODELS];
    /* 0xF8 */ ARenderBuf* m_pRenderBufs;                 // 16 x 16 of them
    /* 0xFC */ unsigned char m_unkFC[0x3FC];
    /* 0x4F8 */ bool m_unk4F8;
    /* 0x4FC */ int m_unk4FC;
    /* 0x500 */ int m_unk500;
    /* 0x504 */ AreaIterator m_oAreaEnd;                  // name: function (AreaIteratorEnd)
    /* 0x538 */ unsigned char m_unk538[0x60];
    /* 0x598 */ unsigned int m_unk598;             // set by Render
    /* 0x59C */ Toshi::TNodeList<ARenderBuf::Effect> m_unk59C;
    /* 0x5AC */ Toshi::TNodeList<ARenderBuf::Effect> m_unk5AC;
    /* 0x5BC */ int m_aiUpgradeCost[3];                      // names: caller (GetUpgradeCost): small to medium, medium to large, small to large
    friend class AWallLayingState;
    /* 0x5C8 */ int m_iWallCount;
    /* 0x5CC */ int m_iNumWallsAllowed;
    /* 0x5D0 */ const AGeom* m_pCollisionGeom;

public:
    __declspec(dllexport) static void __stdcall ClearUpgradeFlag()
    {
        g_850460 = false;
    }

public:
    AWallUnitNode* AddPost(WALLTYPE type, const Toshi::TVector3& position, const Toshi::TVector3& facing);
    AWallUnitNode* AddAddon(AUnitBuilding* addon, WALLTYPE type, const Toshi::TVector3& position, const Toshi::TVector3& facing);
    AWallUnitNode* GetPost(int x, unsigned int z) const;
    AWallUnitNode* FindWeakestWall(AWallUnitNode* post, bool unk);          // meaning of the flag not known yet
    void SetSurroundingElectricity(AWallUnitNode* post, bool electric);

private:
    void InsertNewWallNode(AWallUnitNode& node);
    void RecalcPost(AWallUnitNode* post);
    void FreePost(AWallUnitNode* post, unsigned int x, unsigned int z);      // name: guess (inlined in DestroyPost)
    void RemoveWallDirFromPost(eWallDirEnum direction, const Toshi::TVector3& position, AWallUnitNode* post);
    void PlaceGateOverSafariNetwork(Toshi::TVector2& position);
    void RenderCollisionBox(const AWallUnitNode& node);

public:
    AWallUnitNode* GetWall(int x, int y, eWallDirEnum direction, bool flag) const;

public:
    enum WALLADDON_TYPE { WALLADDON_GATE, WALLADDON_VENT, WALLADDON_HATCH, WALLADDON_SAFARI };
    AUnitFactoryUnitType* GetTypeInfoForAddon(WALLADDON_TYPE type);
    // Inline in the original: GetTypeInfoForAddon has the same tests without a call.
    __declspec(dllexport) const char* GetIniNameForAddon(WALLADDON_TYPE type)
    {
        switch (type)
        {
        case WALLADDON_GATE:
            return "gate";
        case WALLADDON_VENT:
            return "vent";
        case WALLADDON_HATCH:
            return "hatch";
        case WALLADDON_SAFARI:
            return "safari";
        }
        return "";
    }

private:
    /* 0x5D4 */ APrimWallManagerPlugin* m_pCollisionPrim;     // name: guess (Create makes m_pCollisionGeom from it)
    /* 0x5D8 */ AWallUnitNode m_oWall;                        // GetWall fills it for a caller; its unit stands alone. name: guess

public:
    void SetFenceExclusionZone(AUnit& unit, bool enable);

public:
    AWallUnitNode * ChangeWallIntoAddon(AWallUnitNode *, WALLADDON_TYPE, bool, AUnit *);

public:
    void RenderScene(Toshi::TScene &);
    void RenderModel(AWallUnitNode* node);

public:
    void SetRenderBufDirty(unsigned int, unsigned int);
    AreaIterator AreaIteratorBegin(int left, int top, int right, int bottom);
    const AreaIterator& AreaIteratorEnd() const;
    void SetRenderBufDirty(unsigned int, unsigned int, unsigned int, unsigned int);

public:
    void Destroy();
    void DestroyAllUnits();
    void WriteSaveData(Toshi::TFile *);
    void ReadSaveData(Toshi::TFile *);
    void ReadSaveDataV11(Toshi::TFile *);
    bool Create();
    AWallUnitNode* AddWall(WALLTYPE type, const Toshi::TVector3& position, const Toshi::TVector3& facing);

private:
    AWallUnitNode* CreatePostUnit(const Toshi::TVector2& position, eWallDirEnum direction, eWallDirEnum modelDirection, unsigned int exits);
    void SetFenceHeight(AWallUnitNode* fence);

public:
    bool Serialise(ASaveData &);
    bool Deserialise(ASaveData &);

public:
    AWallUnitNode * GetClosestAddon(Toshi::TVector3 const &, int);

public:
    void DestroyWall(AWallUnitNode*, bool, bool);

public:
    bool CreateWall(AWallManager::WALLSIZE, Toshi::TVector3, Toshi::TVector3, float);

public:
    void GetJoiningPosts(AWallUnitNode*, AWallUnitNode*&, AWallUnitNode*&) const;

private:
    static bool sm_bUpgradeDone;

public:
    static const Toshi::TCString sm_aszWallNames[];


public:
    AWallManager::WALLADDON_TYPE GetWallAddonType(const Toshi::TPCString& name);

public:
    AWallManager::WALLSIZE GetWallSectionSize(const Toshi::TPCString& name);

public:
    AWallUnitNode* GetAddonConnectedToPost(AWallUnitNode const*) const;

public:
    void Render(Toshi::TPlane* planes, unsigned int count);

public:
    static void __stdcall f5f0a80();
    static void __stdcall f5f0af0(AWallUnitNode* wall, int index);
};

#endif
