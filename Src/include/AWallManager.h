// AWallManager (SimJP.exe): builds and draws the fences and walls of the park.
#ifndef AWALLMANAGER_H
#define AWALLMANAGER_H
#include "TObject.h"

using Toshi::TClass;
using Toshi::TObject;

class AGeom;
class AWallUnitNode;

namespace Toshi
{
class TGFXFileInstanceObject;
class TScene;
template <class T> class TQList;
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
    TOSHI_DECLARE_CLASS(AWallManager)

public:
    enum WALLSIZE { };

public:
    Toshi::TGFXFileInstanceObject* GetWallModel(unsigned int model);
    static bool UpgradeDone();
    static Toshi::TScene* GetScene();
    int GetNumWallsAllowed();
    int GetWallCount();
    AWallUnitNode* GetWall(AUnit* unit);
    static float GetModelYRot(eWallDirEnum direction);
    const Toshi::TQList<AWallUnitNode>* GetPostList();
    int GetPostListTotalLength();
    int GetPostListWidth();
    void SetCurWallType(WALLSIZE size);
    WALLSIZE GetCurWallSize() const;
    static AWallManager* GetWallManager();
private:
    bool IsWallOn45DegAngle(unsigned int direction) const;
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
    /* 0x5C */ unsigned char m_unk5C[0x54];
    /* 0xB0 */ Toshi::TGFXFileInstanceObject* m_apWallModels[0x146];
    /* 0x5C8 */ int m_iWallCount;
    /* 0x5CC */ int m_iNumWallsAllowed;
    /* 0x5D0 */ const AGeom* m_pCollisionGeom;

public:
    static void __stdcall ClearUpgradeFlag();

private:
    void RenderCollisionBox(const AWallUnitNode& node);

public:
    AWallUnitNode* GetWall(int x, int y, eWallDirEnum direction, bool flag) const;

public:
    enum WALLADDON_TYPE { WALLADDON_GATE, WALLADDON_VENT, WALLADDON_HATCH, WALLADDON_SAFARI };
    const char* GetIniNameForAddon(WALLADDON_TYPE type);
};

#endif
