// AGameController (SimJP.exe): owns the park, its managers and the scene graph groups.
#ifndef AGAMECONTROLLER_H
#define AGAMECONTROLLER_H
#include "TNodeList.h"
#include "TObject.h"
#include "TTask.h"

using Toshi::TClass;
using Toshi::TObject;

class ACheatActivator;
class ARootState;
class AParkManager;
class ASaveData;
class ATarget;
class ATargetController;
class AUnitManager;

namespace Toshi
{
class TJPShadowFudgeNode;
class TLightingNode;
class TMaterial;
class TTextureResource;
}

extern Toshi::TTextureResource* g_8c4880[];

class AParticleSystem;

class AGameController : public Toshi::TTask
{
    TOSHI_DECLARE_CLASS(AGameController)

public:
    AGameController();
    virtual ~AGameController();
    virtual bool OnCreate();
    virtual bool OnUpdate(float deltaTime);
    virtual void OnDestroy();
    virtual void OnActivate();
    virtual void OnDeactivate();

public:
    enum SCENEGRAPHMODELGROUPS { };
    enum MOVIE { };
    enum GAME_EVENT_POPUP { };
    // The parts of the game a mission can switch off; names from the texts of AMissionParser::GameSystemToString
    enum GAMESYSTEMS
    {
        GAMESYSTEM_NONE = 0,
        GAMESYSTEM_DNA = 0x1,
        GAMESYSTEM_ECONOMY = 0x2,
        GAMESYSTEM_VISITORPOOL = 0x4,
        GAMESYSTEM_CORPORATE = 0x8,
        GAMESYSTEM_BUILDMENU = 0x10,
        GAMESYSTEM_ENCLOSUREANALYSER = 0x20,
        GAMESYSTEM_UNK40 = 0x40,    // its text is "DNA Acquisition" too
        GAMESYSTEM_MAIL = 0x80
    };
    // What the list at 0xE0 holds is not known: objects that the controller deletes
    class GameTask : public Toshi::TObject, public Toshi::TNodeList<GameTask>::TNode               // name: invented
    {
    };
    class FlushDinosaurModelsEvent { };
    class MovieFinishedEvent
    {
    public:
        MovieFinishedEvent(MOVIE movie) : m_eMovie(movie) {}

        /* 0x00 */ MOVIE m_eMovie;
    };

public:
    // In-class inline: the original never calls it out of line.
    __declspec(dllexport) ACheatActivator* GetCheatActivator()
    {
        return m_pCheatActivator;
    }
    Toshi::TEmitter<AGameController, FlushDinosaurModelsEvent>& GetFlushDinosaurModelsEmitter();
    // In-class inline: AParkInfo::Create reads the emitter in place.
    __declspec(dllexport) Toshi::TEmitter<AGameController, MovieFinishedEvent>& GetMovieFinishedEmitter()
    {
        return m_oMovieFinishedEmitter;
    }
    void ResetForNewGame();
    // In-class inline: the original never calls these two, other classes contain their code. The flag itself is private there
    // (its exported name says so).
    __declspec(dllexport) static bool IsInitialisePark()
    {
        return sm_bInitializePark;
    }
    __declspec(dllexport) static void SetInitialisePark(bool initialise)
    {
        sm_bInitializePark = initialise;
    }
    // In-class inline: the original never calls it out of line.
    __declspec(dllexport) Toshi::TJPShadowFudgeNode* GetShadowingSceneGraphGroup(unsigned int group)
    {
        return m_apShadowingGroups[group];
    }
    // In-class inline: the original never calls it out of line.
    __declspec(dllexport) Toshi::TLightingNode* GetSceneGraphGroup(unsigned int group)
    {
        return m_apSceneGroups[group];
    }
    Toshi::TMaterial* GetInvalidRoadMat();
    // In-class inline: the original never calls it out of line.
    __declspec(dllexport) bool IsParkVisible() const
    {
        return m_bParkVisible;
    }
    void SetParkVisible(bool visible);
    void UseCameraManagerAsTarget(bool use);
    AParticleSystem* GetParticleSystem() const;
    // inline export (its copy sits in the inline export block; APlayerInfo::CanCost inlines it)
    __declspec(dllexport) bool AreGameSystemsDisabled(unsigned int systems) const
    {
        if ((m_uiDisabledSystems & systems) != 0)
        {
            return true;
        }
        return false;
    }
    // In-class inline: the original never calls it out of line.
    __declspec(dllexport) void DisableGameSystems(unsigned int systems)
    {
        m_uiDisabledSystems |= systems;
    }
    // In-class inline: the original never calls it out of line.
    __declspec(dllexport) void EnableGameSystems(unsigned int systems)
    {
        m_uiDisabledSystems &= ~systems;
    }
    // In-class inline: the original never calls it out of line.
    __declspec(dllexport) ATarget* GetTarget()
    {
        return m_pTarget;
    }
    // In-class inline: the original never calls it out of line (ARootTask::GetUnitManager reads the pointer directly).
    __declspec(dllexport) AUnitManager* GetUnitManager()
    {
        return m_pUnitManager;
    }
    void QueueGameEventPopup(GAME_EVENT_POPUP popup, bool unk);
    void QueueMovie(MOVIE movie, float a, bool b, float c);
    void UpdateMipTweaks();
    bool PlayMovie(MOVIE movie, ARootState* returnState);
    Toshi::TTextureResource* GetTexture(unsigned int index);
    AParkManager* GetParkManager();
    bool Serialise(ASaveData& data);
    bool Deserialise(ASaveData& data);
    const AParkManager* GetParkManagerConst() const;
    float GetWaterHeight();
    Toshi::TMaterial* GetMaterial(unsigned int index);

private:
    static bool sm_bInitializePark;     // true while a park is being set up
    /* 0x24 */ AUnitManager* m_pUnitManager;
    /* 0x28 */ AParkManager* m_pParkManager;
    /* 0x2C */ ATarget* m_pTarget;
    friend class AUnitDinosaur;
    /* 0x30 */ Toshi::TLightingNode* m_apSceneGroups[11];
    /* 0x5C */ Toshi::TJPShadowFudgeNode* m_apShadowingGroups[11];
    /* 0x88 */ Toshi::TMaterial* m_apMaterials[17];
    /* 0xCC */ Toshi::TMaterial* m_pInvalidRoadMat;
    /* 0xD0 */ float m_fWaterHeight;
    /* 0xD4 */ unsigned int m_uiDisabledSystems;
    /* 0xD8 */ bool m_bParkVisible;
    /* 0xD9 */ unsigned char m_unkD9[3];
    /* 0xDC */ ATargetController* m_pTargetController;    // name: guess (OnCreate passes it to ATarget::SetTargetController)
    /* 0xE0 */ Toshi::TNodeList<GameTask> m_oUnkE0;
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
    void SetWaterHeight(float);

private:
    void LoadTextures();
    void UnloadTextures();

public:
    void SetAlphaUnitAmbient(float, float, float);
};

#endif
