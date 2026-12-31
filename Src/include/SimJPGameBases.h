// The game classes of SimJP.exe that the units in Units.dll work with. Units.dll imports their functions, so only what it
// uses is declared; the full classes are in the headers of the same names.
#ifndef SIMJPGAMEBASES_H
#define SIMJPGAMEBASES_H
#include "SimJPUnitBases.h"
#include "TCString.h"
#include "TGUIWidget.h"
#include "TPriList.h"
#include "TRandom.h"
#include "TTask.h"
#include "TVector.h"
#include "TVector.h"

class AAnimationRef;
class AGUIRenderObject;
class ARootTask;

enum OBJECT_ANIM_STATES { };

class AFadeDist
{
public:
    enum Type { };
};

class SIMJP_API ALocator
{
public:
    void GetTranslate(Toshi::TVector3& translate);
    void GetQuaternion(Toshi::TQuaternion& quaternion);
};

class SIMJP_API ALocatorSet
{
public:
    ALocator* GetLocator(const Toshi::TCString& name);
};

// The model of an animatable object; only its flags are known here
class AAnimatableModel
{
public:
    /* 0x00 */ unsigned char m_unk00[0x20];
    /* 0x20 */ Toshi::TVector3 m_unk20;
    /* 0x2C */ unsigned char m_unk2C[0x14];
    /* 0x40 */ unsigned int m_uiFlags;          // 0x200: visible (AAnimatableObject::IsVisible)
};

class SIMJP_API AAnimatableObjectType
{
public:
    static OBJECT_ANIM_STATES __stdcall FindState(Toshi::TCString& name);
};

class SIMJP_API AAnimationRef
{
public:
    static const float DEFAULT_ANIM_WEIGHT;
    static const float DEFAULT_ANIM_SPEED;
    static const bool DEFAULT_NOTIFY_MODE;
    static const float DEFAULT_ANIM_PRIORITY;
    static const float DEFAULT_ANIM_BLENDIN_DURATION;
    static const float DEFAULT_ANIM_BLENDOUT_DURATION;
    static const float DEFAULT_ANIM_START;
    static const float DEFAULT_ANIM_END;
};

// A value passed to a script action or a breakpoint (SimJP's AParam.h)
class SIMJP_API AParam
{
public:
    AParam(const bool& value);
    AParam(const float& value);
    AParam(const char* value);
    ~AParam();

private:
    /* 0x00 */ int m_eType;
    /* 0x04 */ int m_iValue;
};

// A list of values (SimJP's AParams.h)
class SIMJP_API AParams : public Toshi::TObject
{
public:
    AParams();
    virtual ~AParams();
    // In-class inline: Units.dll never calls them out of line.
    int NumParams() const { return m_iNumParams; }
    const AParam& GetParam(int index) const { return m_pParams[index]; }
    void SetParam(int index, const AParam& param);
    void SetNumParams(int numParams);

private:
    /* 0x04 */ int m_iNumParams;
    /* 0x08 */ AParam* m_pParams;
};

// The function of the unit that a breakpoint calls (SimJP's AAnimBreakpoint.h)
struct AAnimFnPtrWrapper
{
    /* 0x0 */ void (AVisibleUnit::*m_pFunction)(const AAnimBreakpoint* breakpoint);
};

// A point in an animation that calls back (SimJP's AAnimBreakpoint.h)
class SIMJP_API AAnimBreakpoint : public Toshi::TNodeList<AAnimBreakpoint>::TNode
{
public:
    AAnimBreakpoint();
    ~AAnimBreakpoint();
    // In-class inline: Units.dll inlines it into the units that add breakpoints.
    void SetBPData(unsigned char type, float time, const AParams& userData, const AAnimFnPtrWrapper& callback)
    {
        m_ucType = type;
        m_fTime = time;
        m_oUserData.SetNumParams(userData.NumParams());
        for (int i = 0; i < userData.NumParams(); i++)
        {
            m_oUserData.SetParam(i, userData.GetParam(i));
        }
        m_oCallback = callback;
    }

private:
    /* 0x0C */ unsigned char m_ucType;
    /* 0x10 */ float m_fTime;
    /* 0x14 */ AParams m_oUserData;
    /* 0x20 */ AAnimFnPtrWrapper m_oCallback;
    /* 0x28 */ int m_unk28;
};

class SIMJP_API AAnimatableObject : public Toshi::TObject
{
public:
    static AAnimatableObject* __stdcall LoadAnimatableObject(const Toshi::TCString& name, AFadeDist::Type fade, bool visible);
    ALocatorSet* GetLocatorSet();
    void AttachToUnit(AAnimatableObject* object, ALocator* locator, ALocator* ownLocator);
    bool DetachFromUnit(AAnimatableObject* object);
    bool IsAttached() const;
    void SetUpdateModel(bool update);
    bool StopAllUserAnimations(bool immediately);
    bool SetLockLastPose(OBJECT_ANIM_STATES state, const Toshi::TCString& name, bool enable);
    void SetFacingDirect(const Toshi::TVector3& facing);
    void SetVisible(bool visible);
    void SetRender(bool render, bool shadow);
    void SetQuatDirect(const Toshi::TQuaternion& rotation);
    void SetTranslateDirect(const Toshi::TVector3& position);
    void PlayAnim(OBJECT_ANIM_STATES state, const Toshi::TCString& name, bool loop, bool blend);
    bool AddAnimBreakpoint(OBJECT_ANIM_STATES state, const Toshi::TCString& name, AAnimBreakpoint* breakpoint);
    const AAnimationRef* PlayAnimExplicit(OBJECT_ANIM_STATES state, const Toshi::TCString& name, float weight, float speed, float loop, bool looping,
                                          float priority, float blendIn, float blendOut, float start, float end);
    // In-class inline: Units.dll never calls it out of line.
    bool IsVisible() { return m_pModel == 0 ? false : (m_pModel->m_uiFlags & 0x200) != 0; }
    bool IsRender() { return m_pModel == 0 ? false : (m_pModel->m_uiFlags & 0x40000) != 0; }
    AAnimatableModel* GetModel() { return m_pModel; }

private:
    /* 0x04 */ unsigned char m_unk04[0x7C];
    /* 0x80 */ AAnimatableModel* m_pModel;
};

class SIMJP_API ASaveData
{
public:
    void PutValue(const char* label, const int& value);
    void PutValue(const char* label, const float& value);
    void PutValue(const char* label, const bool& value);
    void PutValue(const char* label, const Toshi::TVector3& value);
    void PutValue(const char* label, const Toshi::TQuaternion& value);
    bool GetValue(const char* label, int& value);
    bool GetValue(const char* label, float& value);
    bool GetValue(const char* label, bool& value);
    bool GetValue(const char* label, Toshi::TVector3& value);
    bool GetValue(const char* label, Toshi::TQuaternion& value);
    unsigned short GetClassVersionMajor(const Toshi::TClass& cls);
};

class SIMJP_API ADynamics
{
public:
    ADynamics();
    virtual ~ADynamics();
    bool Serialise(ASaveData& data);
    bool Deserialise(ASaveData& data);
    bool IsAtRest()
    {
        return m_bAtRest;
    }
    void Initialise();
    bool OnUpdate(float deltaTime);
    void UseIntegration_Euler();
    void TumbleEffect_EmitDust(bool enable);
    void SetYawSpeedToVelocityRatio(const float& value);
    void SetRollSpeedToVelocityRatio(const float& value);
    void SetFriction(const float& friction);
    void SetBounceFactor(const float& factor);
    void StartTumbleEffect(const Toshi::TVector3& velocity);
    void SetCollisionRadius(const float& radius);
    void SetEuler(const float& yaw, const float& roll);
    void SetCurrentVelocity(const Toshi::TVector3& velocity);
    void SetCurrentPosition(const Toshi::TVector3& position);
    void SetCurrentOrientation(const Toshi::TQuaternion& orientation);

private:
    /* 0x04 */ unsigned char m_unk04[0x64];
    /* 0x68 */ bool m_bAtRest;                  // as in SimJP's ADynamics.h
    /* 0x69 */ unsigned char m_unk69[0x3];
};

// The particle system's classes, only as far as Units reads them
class AParticles
{
public:
    // the slots of the original vtable (names: AParticles.h)
    virtual ~AParticles();
    virtual void Initialize();
    virtual void Deinitialize();
    virtual unsigned int GetVertsPerNumParticles(unsigned int count);
    virtual int GetMeshType();
    virtual AUnit* GetOwner();
    virtual unsigned int GetMaxNumParticles();
    virtual unsigned int GetMinNumParticles();
    virtual void vf8(unsigned short count);
    virtual void SetNumParticles(unsigned int count);
    virtual float vf10();
    virtual void vf11(float minimum, float maximum);
    virtual bool IsVisible();
    virtual void SetMaterial(int material);
    virtual bool vf14();
    virtual bool Update(float deltaTime);
    virtual void Render();

    unsigned int GetNumParticles() const { return m_usNumParticles; }

protected:
    /* 0x04 */ unsigned short m_usNumParticles;
    /* 0x06 */ unsigned char m_unk06[0x16];
};

class ASplashParticles : public AParticles
{
public:
    virtual void vf17(const Toshi::TVector3& direction);
    virtual void vf18(float a);
    virtual void vf19(float a);
    virtual void vf20(int a, float b);
    virtual void vf21(float a);
    virtual void vf22(const Toshi::TVector4& colour);
    virtual void vf23();
    virtual void vf24(const Toshi::TVector4& colour);
    virtual void vf25();
    virtual void vf26();
    virtual void vf27(AUnit* owner);
    virtual void vf28(int a, int b);
    virtual void vf29(bool a);
    virtual void vf30(bool a);

    /* 0x1C */ unsigned char m_unk1C[0x30];
    /* 0x4C */ float m_unk4C;
    /* 0x50 */ unsigned char m_unk50[8];
    /* 0x58 */ ALocator* m_pLocator;
    /* 0x5C */ unsigned char m_unk5C[0x60];
    /* 0xBC */ float m_unkBC;
    /* 0xC0 */ unsigned char m_unkC0[0x1C];
    /* 0xDC */ Toshi::TVector3 m_unkDC;
};

class ATornadoParticles : public AParticles
{
public:
    /* 0x1C */ unsigned char m_unk1C[0x88];
    /* 0xA4 */ float m_unkA4;
    /* 0xA8 */ unsigned char m_unkA8[4];
    /* 0xAC */ int m_unkAC;
    /* 0xB0 */ unsigned char m_unkB0[4];
    /* 0xB4 */ bool m_unkB4;
};

class SIMJP_API AAnimParticleLibrary
{
public:
    class AAnimParticleSetting
    {
    public:
        virtual ~AAnimParticleSetting();
        virtual void vf1(ASplashParticles* particles);        // passes the values on to the particles

        /* 0x04 */ unsigned char m_unk04[0x68];
        /* 0x6C */ float m_unk6C;
        /* 0x70 */ float m_unk70;
        /* 0x74 */ float m_unk74;
        /* 0x78 */ float m_unk78;
        /* 0x7C */ float m_unk7C;
    };

    AAnimParticleSetting* GetSetting(const Toshi::TCString& name);
};

class SIMJP_API ASoundManager
{
public:
    int PlaySound3D(int sound, const Toshi::TVector3& position);
    bool SetPitch(int handle, float pitch);
};

class SIMJP_API AParticleSystem
{
public:
    void StopParticles(AParticles* particles);
    ATornadoParticles* CreateTornadoParticles(AUnit* unit);
    ASplashParticles* CreateSplashParticles(const Toshi::TVector3& position, const Toshi::TVector3& direction, float, float, float, float,
                                            float, float);
    AAnimParticleLibrary* GetAnimParticleLibrary() { return m_pAnimParticleLibrary; }

private:
    /* 0x000 */ unsigned char m_unk000[0x7F0];
    /* 0x7F0 */ AAnimParticleLibrary* m_pAnimParticleLibrary;
};

class SIMJP_API AGameController
{
public:
    class FlushDinosaurModelsEvent { };

    AParticleSystem* GetParticleSystem() const;
    // In-class inline: the original never calls it out of line.
    Toshi::TLightingNode* GetSceneGraphGroup(unsigned int group)
    {
        return m_apSceneGroups[group];
    }
    // In-line in Units.dll: the hatchery dialog reads the emitter in place.
    Toshi::TEmitter<AGameController, FlushDinosaurModelsEvent>& GetFlushDinosaurModelsEmitter()
    {
        return m_oFlushDinosaurModelsEmitter;
    }

private:
    /* 0x00 */ unsigned char m_unk00[0x30];
    /* 0x30 */ Toshi::TLightingNode* m_apSceneGroups[11];
    /* 0x5C */ unsigned char m_unk5C[0xA0];
    /* 0xFC */ Toshi::TEmitter<AGameController, FlushDinosaurModelsEvent> m_oFlushDinosaurModelsEmitter;
};

class SIMJP_API ARenderer
{
public:
    void AddRenderObject(AGUIRenderObject* object, int priority);
    void RemoveRenderObject(AGUIRenderObject* object);
};

class SIMJP_API AGUIRenderObject : public Toshi::TGUIWidget, public Toshi::TPriList<AGUIRenderObject>::TNode
{
public:
    virtual ~AGUIRenderObject();
    void Clear();
    void ForceModelUpdate();
    virtual AGUIRenderObject* Clone() const;
    virtual void Layout(short width, short height);
    // In-class inline as in SimJP's AGUIRenderObject.h
    Toshi::TLightingNode* GetLight(int index)
    {
        return m_apLights[index];
    }

private:
    /* 0x98 */ unsigned char m_unk98[0xC];
    /* 0xA4 */ Toshi::TArray<Toshi::TLightingNode*> m_apLights;
    /* 0xB4 */ unsigned char m_unkB4[0x18];
};

class SIMJP_API AGUIRenderModel : public AGUIRenderObject
{
public:
    AGUIRenderModel(bool lit, bool rotating);
    void SetViewAngle(float angle);
    AAnimatableObject* SetModel(const char* model, const char* animation);
    void SetViewRadius(float radius);
    void SetModelOffset(const Toshi::TVector3& offset);
    void SetModelAngle(float angle);
    void Load(AUnitFactoryUnitType* unitType);

private:
    /* 0xCC */ unsigned char m_unkCC[0x38];
};

class AMiniGameState;

class SIMJP_API ADefaultState
{
public:
    static Toshi::TClass m_sClass;
};

// A state of the game, only as far as Units calls it
class ARootState : public Toshi::TObject
{
public:
    // the slots of the original vtable up to TransferControl (names: ARootState.h)
    virtual void vf3();
    virtual bool vf4();
    virtual bool vf5();
    virtual bool vf6();
    virtual bool vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void TransferControl(ARootState* state);            // slot 14
};

class AMiniGameState : public ARootState
{
};

class SIMJP_API ARootStateController
{
public:
    ARootState& GetCurrentGameState();
    void ReturnToState(const Toshi::TClass& stateClass);
};

class SIMJP_API AMiniGameController
{
public:
    enum EnumeratedMiniGameType                 // names: AMission.h
    {
        MINIGAME_RANGER_ATTACK,
        MINIGAME_SAFARI,
        MINIGAME_BALLOON
    };

    AMiniGameState* CreateMiniGame(AUnit* unit, EnumeratedMiniGameType type, const int& list, const bool& fadeIn);
};

// The accessors are inline: Units.dll never calls them.
class ARootTask : public Toshi::TTask
{
public:
    SIMJP_API ARootStateController* GetRootStateController() const;
    AGameController* GetGameController() { return m_pGameController; }
    ARenderer* GetRenderer() { return m_pRenderer; }
    AParticleSystem* GetParticleSystem() const { return m_pParticleSystem; }
    Toshi::TRandom& GetRandom() { return m_oRandom; }
    ASoundManager* GetSoundSystem() { return m_pSoundSystem; }

private:
    /* 0x24 */ unsigned char m_unk24[0x8];
    /* 0x2C */ AGameController* m_pGameController;
    /* 0x30 */ unsigned char m_unk30[0xC];
    /* 0x3C */ Toshi::TRandom m_oRandom;
    /* 0xD0 */ unsigned char m_unkD0[4];
    /* 0xD4 */ ARenderer* m_pRenderer;
    /* 0xD8 */ unsigned char m_unkD8[4];
    /* 0xDC */ ASoundManager* m_pSoundSystem;
    /* 0xE0 */ unsigned char m_unkE0[0x14];
    /* 0xF4 */ AParticleSystem* m_pParticleSystem;
};

class SIMJP_API AApplication
{
public:
    ARootTask* GetRootTask() const;
};
extern SIMJP_API AApplication g_oTheApp;

class SIMJP_API AParkInfo
{
public:
    void HaveHadTornado();
    void HaveHadTornadoFatality();
};

class AWeatherManager
{
public:
    const Toshi::TQuaternion& GetWindOrientation() const { return m_oWindOrientation; }       // name: guess

private:
    /* 0x000 */ unsigned char m_unk00[0x2C4];
    /* 0x2C4 */ Toshi::TQuaternion m_oWindOrientation;       // name: caller (AUnitWaypoint turns its flag to it)
};

class ADNAManager;
class ASimJPTerrain;

class SIMJP_API AParkManager
{
public:
    static AParkInfo* __stdcall GetParkInfo() { return m_pParkInfo; }
    static AWeatherManager* __stdcall GetWeatherManager() { return m_pWeatherManager; }
    static AMiniGameController* __stdcall GetMiniGameController() { return m_pMiniGameController; }
    static ADNAManager* __stdcall GetDNAManager() { return m_pDNAManager; }
    static ASimJPTerrain* __stdcall GetSimJPTerrain() { return m_pSimJPTerrain; }

private:
    static AParkInfo* m_pParkInfo;
    static ADNAManager* m_pDNAManager;
    static AWeatherManager* m_pWeatherManager;
    static AMiniGameController* m_pMiniGameController;
    static ASimJPTerrain* m_pSimJPTerrain;
};

// a unit that moves by itself; AUnitTornado's members start right behind it
class SIMJP_API AActiveUnit : public AVisibleUnit
{
public:
    AActiveUnit();
    virtual ~AActiveUnit();
    void SetDisplayPanic(bool panic);

protected:
    virtual bool OnCreate();
    virtual void Imp_UpdateControl(float deltaTime);
    virtual void Imp_UpdateAesthetics(float deltaTime);
    virtual void OnDestroy();
    virtual void OnLoadBehaviour();

    enum EGENERIC_BEHAVIOUR_TYPES
    {
        GENERIC_BEHAVIOURS_CARNIVORE = 0     // name: guess (LoadGenericBehaviours: type 0 loads the carnivore set)
    };
    static void __stdcall LoadGenericBehaviours(EGENERIC_BEHAVIOUR_TYPES type, const Toshi::TCString& unitName);
};

class SIMJP_API AUnitBehaviourMgr
{
public:
    void LoadBehaviour(const Toshi::TCString& unitName, const Toshi::TCString& fileName, const Toshi::TCString& name, unsigned int behaviour);
    void LoadBehaviourCallable(const Toshi::TCString& fileName, const Toshi::TCString& name);
};

class SIMJP_API AUnitBehaviour
{
public:
    AUnitBehaviour();
    void Create(AActiveUnit* unit);

private:
    /* 0x000 */ unsigned char m_unk000[0x19C];
};

class SIMJP_API AUnitDinosaur : public AActiveUnit
{
public:
    AUnitDinosaur();
    virtual ~AUnitDinosaur();
    virtual bool OnCreate();

    /* 0x034 */ unsigned char m_unk34[0x74];
    /* 0x0A8 */ AUnitBehaviour* m_pBehaviour;
    /* 0x0AC */ unsigned char m_unkAC[0xB8];
    /* 0x164 */ unsigned int m_unk164;      // flag bits
    /* 0x168 */ unsigned char m_unk168[0xA8];
    /* 0x210 */ int m_unk210;
    /* 0x214 */ unsigned char m_unk214[0x4];
    /* 0x218 */ int m_unk218;
    /* 0x21C */ unsigned int m_unk21C;
    /* 0x220 */ int m_unk220;
    /* 0x224 */ float m_unk224;
    /* 0x228 */ float m_unk228;
    /* 0x22C */ unsigned char m_unk22C;
    /* 0x22D */ unsigned char m_unk22D[0x3];
    /* 0x230 */ int m_unk230;
    /* 0x234 */ float m_unk234;
    /* 0x238 */ int m_unk238;
    /* 0x23C */ int m_unk23C;
    /* 0x240 */ int m_unk240;
    /* 0x244 */ int m_unk244;
    /* 0x248 */ int m_unk248;
    /* 0x24C */ int m_unk24C;
    /* 0x250 */ int m_unk250;
    /* 0x254 */ float m_unk254;
    /* 0x258 */ int m_unk258;
    /* 0x25C */ int m_unk25C;
    /* 0x260 */ unsigned char m_unk260[0x4];
    /* 0x264 */ float m_unk264;
    /* 0x268 */ float m_unk268;
    /* 0x26C */ unsigned int m_unk26C;
    /* 0x270 */ int m_unk270;
    /* 0x274 */ float m_unk274;
    /* 0x278 */ float m_unk278;
    /* 0x27C */ unsigned char m_unk27C;
    /* 0x27D */ unsigned char m_unk27D[0x1];
    /* 0x27E */ unsigned char m_unk27E;
    /* 0x27F */ unsigned char m_unk27F;
    /* 0x280 */ unsigned char m_unk280;
    /* 0x281 */ unsigned char m_unk281;
    /* 0x282 */ unsigned char m_unk282[0x6];
    /* 0x288 */ float m_unk288;
    /* 0x28C */ unsigned char m_unk28C[0x4];
    /* 0x290 */ float m_unk290;
    /* 0x294 */ int m_unk294;
    /* 0x298 */ unsigned char m_unk298[0xC];
    /* 0x2A4 */ float m_unk2A4;
    /* 0x2A8 */ int m_unk2A8;
    /* 0x2AC */ int m_unk2AC;
    /* 0x2B0 */ unsigned char m_unk2B0;
    /* 0x2B1 */ unsigned char m_unk2B1[0x53];
};


#endif
