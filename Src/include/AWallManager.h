// AWallManager (SimJP.exe): builds and draws the fences and walls of the park.
#ifndef AWALLMANAGER_H
#define AWALLMANAGER_H
#include "TVector.h"
#include "TObject.h"
#include "TPString.h"

using Toshi::TClass;
using Toshi::TObject;

class ASaveData;
namespace Toshi { class TFile; }

class AGeom;
class AWallUnitNode;
class AUnitFactoryUnitType;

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

class AWallManager;
extern bool g_850460;
extern Toshi::TScene* g_850464;
extern float g_8b2a00[];
extern AWallManager* g_850468;

class AUnit;

class AWallManager;
extern AWallManager* g_8500a8;

class AWallManager : public Toshi::TObject
{
    friend class AGameController;
    TOSHI_DECLARE_CLASS(AWallManager)

public:
    AWallManager();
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
    void ConvertEnumDirToVector(eWallDirEnum direction, Toshi::TVector3& vector);
    unsigned char RotateExitsFromTop(unsigned char exits, eWallDirEnum direction);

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
    /* 0x04 */ unsigned char m_unk04[0x14];
    /* 0x18 */ const Toshi::TQList<AWallUnitNode>* m_pPostList;
    /* 0x1C */ unsigned char m_unk1C[0xC];
    /* 0x28 */ WALLSIZE m_eCurWallSize;
    /* 0x2C */ unsigned char m_unk2C[0x28];
    /* 0x54 */ int m_iPostListTotalLength;
    /* 0x58 */ int m_iPostListWidth;
    /* 0x5C */ unsigned char m_unk5C[0x34];
    /* 0x90 */ AWallUnitNode* m_apSelectedWalls[8];     // name: function (SetSelectedWall)
    /* 0xB0 */ Toshi::TGFXFileInstanceObject* m_apWallModels[NUM_WALL_MODELS];
    /* 0xF8 */ unsigned char m_unkF8[0x4A0];
    /* 0x598 */ unsigned int m_unk598;             // set by Render
    /* 0x59C */ unsigned char m_unk59C[0x2C];
    friend class AWallLayingState;
    /* 0x5C8 */ int m_iWallCount;
    /* 0x5CC */ int m_iNumWallsAllowed;
    /* 0x5D0 */ const AGeom* m_pCollisionGeom;

public:
    __declspec(dllexport) static void __stdcall ClearUpgradeFlag()
    {
        g_850460 = false;
    }

private:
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
    /* 0x5D4 */ int m_unk5D4;
    /* 0x5D8 */ int m_unk5D8;
    /* 0x5DC */ AWallManager* m_unk5DC;
    /* 0x5E0 */ int m_unk5E0;
    /* 0x5E4 */ unsigned char m_unk5E4[0x24];
    /* 0x608 */ unsigned int m_unk608;

public:
    void SetFenceExclusionZone(AUnit& unit, bool enable);

public:
    AWallUnitNode * ChangeWallIntoAddon(AWallUnitNode *, WALLADDON_TYPE, bool, AUnit *);

public:
    void RenderScene(Toshi::TScene &);

public:
    void SetRenderBufDirty(unsigned int, unsigned int);
    void SetRenderBufDirty(unsigned int, unsigned int, unsigned int, unsigned int);

public:
    void Destroy();
    void DestroyAllUnits();
    void WriteSaveData(Toshi::TFile *);
    void ReadSaveData(Toshi::TFile *);
    void ReadSaveDataV11(Toshi::TFile *);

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
