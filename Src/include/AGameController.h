// AGameController (SimJP.exe): owns the park, its managers and the scene graph groups.
#ifndef AGAMECONTROLLER_H
#define AGAMECONTROLLER_H
#include "TObject.h"

using Toshi::TClass;
using Toshi::TObject;

class ACheatActivator;
class ARootState;
class AParkManager;
class ATarget;
class AUnitManager;

namespace Toshi
{
class TJPShadowFudgeNode;
class TLightingNode;
class TMaterial;
class TTextureResource;
}

extern bool g_83d564;
extern Toshi::TTextureResource* g_8c4880[];

class AGameController : public Toshi::TObject
{
    TOSHI_DECLARE_CLASS(AGameController)

public:
    enum MOVIE { };
    class FlushDinosaurModelsEvent { };
    class MovieFinishedEvent
    {
    public:
        MovieFinishedEvent(MOVIE movie) : m_eMovie(movie) {}

        /* 0x00 */ MOVIE m_eMovie;
    };

public:
    ACheatActivator* GetCheatActivator();
    Toshi::TEmitter<AGameController, FlushDinosaurModelsEvent>& GetFlushDinosaurModelsEmitter();
    Toshi::TEmitter<AGameController, MovieFinishedEvent>& GetMovieFinishedEmitter();
    static bool IsInitialisePark();
    Toshi::TJPShadowFudgeNode* GetShadowingSceneGraphGroup(unsigned int group);
    Toshi::TLightingNode* GetSceneGraphGroup(unsigned int group);
    Toshi::TMaterial* GetInvalidRoadMat();
    bool IsParkVisible() const;
    bool AreGameSystemsDisabled(unsigned int systems) const;
    void DisableGameSystems(unsigned int systems);
    void EnableGameSystems(unsigned int systems);
    ATarget* GetTarget();
    AUnitManager* GetUnitManager();
    void QueueMovie(MOVIE movie, float a, bool b, float c);
    void UpdateMipTweaks();
    bool PlayMovie(MOVIE movie, ARootState* returnState);
    Toshi::TTextureResource* GetTexture(unsigned int index);
    AParkManager* GetParkManager();
    const AParkManager* GetParkManagerConst() const;
    float GetWaterHeight();
    Toshi::TMaterial* GetMaterial(unsigned int index);

private:
    /* 0x04 */ unsigned char m_unk04[0x20];
    /* 0x24 */ AUnitManager* m_pUnitManager;
    /* 0x28 */ AParkManager* m_pParkManager;
    /* 0x2C */ ATarget* m_pTarget;
    /* 0x30 */ Toshi::TLightingNode* m_apSceneGroups[11];
    /* 0x5C */ Toshi::TJPShadowFudgeNode* m_apShadowingGroups[11];
    /* 0x88 */ Toshi::TMaterial* m_apMaterials[17];
    /* 0xCC */ Toshi::TMaterial* m_pInvalidRoadMat;
    /* 0xD0 */ float m_fWaterHeight;
    /* 0xD4 */ unsigned int m_uiDisabledSystems;
    /* 0xD8 */ bool m_bParkVisible;
    /* 0xD9 */ unsigned char m_unkD9[0x17];
    /* 0xF0 */ Toshi::TEmitter<AGameController, MovieFinishedEvent> m_oMovieFinishedEmitter;
    /* 0xFC */ Toshi::TEmitter<AGameController, FlushDinosaurModelsEvent> m_oFlushDinosaurModelsEmitter;
    /* 0x108 */ ACheatActivator* m_pCheatActivator;

public:
    void MovieFinished(MOVIE movie);
    static bool __stdcall PlayMovieInGame(const char* name);
    static bool __stdcall PlayMovieExplicit(const char* name, ARootState* returnState);

private:
    static bool __stdcall PlayMovieAux(MOVIE movie, const char* name, ARootState* returnState, bool inGame);

public:
    static void __stdcall SetInitialisePark(bool initialise);
    static bool ms_bInitialisePark;
};

#endif
