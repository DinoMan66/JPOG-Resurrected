// ARegisteredClasses (SimJP.exe): other registered classes. Only the class registration functions are decompiled so far; members and each
// direct base class (declared as Toshi::TObject, the root of every registered class) are not recovered yet.
#ifndef AREGISTEREDCLASSES_H
#define AREGISTEREDCLASSES_H
#include "AFrontEndController.h"
#include "AFossilHuntWorldMap.h"
#include "ADummyTask.h"
#include "AFeatureInfo.h"
#include "AMusterTrigger.h"
#include "AUnitTypeList.h"
#include "ASimpleAnimation.h"
#include "ADriveClasses.h"
#include "AGUIRenderClasses.h"
#include "APopupHudClasses.h"
#include "APrimPlugins.h"
#include "AKinematicsObstructions.h"
#include "AResearchEffects.h"
#include "ASteerInteractions.h"
#include "AInteriorAnimatingPath.h"
#include "AAreaTrigger.h"
#include "AGeomTemplate.h"
#include "AAnimatableObject.h"
#include "ASteerInteractionNode.h"
#include "TNodeList.h"
#include "TArray.h"
#include "AParams.h"
#include "AHudElement.h"
#include "AFSMParser.h"
#include "APrim.h"
#include "AAwardTrophyEffect.h"
#include "ADrive.h"
#include "ATargetController.h"
#include "TVector.h"
#include "AUnitTimer.h"
#include "ABuildingAnimation.h"
#include "AResearchEffect.h"
#include "AFossilHuntRegionMap.h"
#include "TGUIWidget.h"
#include "AScrollingState.h"
#include "TObject.h"
#ifndef PGUIRENDERER_API
#define PGUIRENDERER_API __declspec(dllimport)
#endif
#include "PGUIRenderer.h"
#include "TNodeWrapper.h"
#include "TTask.h"
#include "TCString.h"
#include "TGUIAudioContext.h"
class APrim;

class AActiveUnit;
class AOptions;
class AUnit;

using Toshi::TClass;
using Toshi::TObject;

class AAdvisorSystem : public Toshi::TTask
{
    TOSHI_DECLARE_CLASS(AAdvisorSystem)

public:
    AAdvisorSystem();
    virtual ~AAdvisorSystem();

public:
    virtual bool OnCreate();
    virtual void OnActivate();
    virtual void OnDeactivate();
};

// The autosave task. Its two settings, AutosaveFrequency and AutosaveFiles, are kept in the options file.
class AAutosaveManager : public Toshi::TTask
{
    TOSHI_DECLARE_CLASS(AAutosaveManager)

public:
    AAutosaveManager();
    virtual ~AAutosaveManager();

    bool DeserialiseOptions(AOptions& options);
    bool SerialiseOptions(AOptions& options);

public:
    virtual bool OnCreate();
    virtual void OnActivate();
    virtual void OnDeactivate();

private:
    /* 0x24 */ bool m_bActive;
    /* 0x28 */ float m_fUnk28;          // cleared on activation; placeholder name
    /* 0x2C */ float m_fAutosaveFrequency; // "AutosaveFrequency" option
    /* 0x30 */ float m_fUnk30;          // cleared on activation; placeholder name
    /* 0x34 */ int m_iAutosaveFiles;    // "AutosaveFiles" option
    /* 0x38 */ int m_iUnk38;            // placeholder name

public:
    static AAutosaveManager* __stdcall GetInstance();

private:
    static AAutosaveManager* s_pInstance;
};

class ASaveData;

class ABuildingAnimationSystem : public Toshi::TTask
{
    TOSHI_DECLARE_CLASS(ABuildingAnimationSystem)

public:
    virtual ~ABuildingAnimationSystem();

public:
    enum BUILDINGANIM { };

public:
    ABuildingAnimationSystem();

private:
    // One building that is being animated. name: guess (AddBuilding fills it)
    struct AnimationNode : public Toshi::TNodeList<AnimationNode>::TNode
    {
        /* 0x0C */ Toshi::TManagedPtr<AUnitProxy> m_oBuilding;
        /* 0x10 */ BUILDINGANIM m_eAnimation;
        /* 0x14 */ float m_fTime;
    };

    /* 0x24 */ Toshi::TNodeList<AnimationNode> m_oActiveNodes;   // names: caller (AddBuilding moves a node from the free list)
    /* 0x34 */ Toshi::TNodeList<AnimationNode> m_oFreeNodes;

public:
    void AddBuilding(AUnitBuilding *, BUILDINGANIM);

public:
    void RemoveAllAnims();
};

namespace Toshi { class TTerrainDecal; }

class AGfxTuneStrata : public AScrollingState
{
    TOSHI_DECLARE_CLASS(AGfxTuneStrata)

public:
    AGfxTuneStrata();
    virtual ~AGfxTuneStrata();
    virtual void OnDeactivate();

public:
    virtual void OnActivate();

private:
    /* 0x60 */ Toshi::TCString* m_pNames;       // name: guess (the constructor fills 12 texts)
    /* 0x64 */ unsigned int m_uiSelected;       // name: caller (ProcessCommand steps through the 12 values)
};

class APointerController : public ATargetController
{
    TOSHI_DECLARE_CLASS(APointerController)

public:
    APointerController();
    virtual ~APointerController();

    virtual void RequestTargetPosition(ATarget& target) const;
};

class ASteer;

class ASteerInteractionNode;

class __declspec(dllexport) AUnitTimers : public Toshi::TObject
{
    TOSHI_DECLARE_CLASS(AUnitTimers)

public:
    AUnitTimers();
    AUnitTimers(const AUnitTimer& timer);

private:
    /* 0x04 */ AUnitTimer m_aTimers[10];

public:
    void SetTimer(const int& index, const float& life);
    void CreateTimer(const int& index, const float& life);
    float GetTimerLife(const int& index);
    float GetTimerStart(const int& index);
    bool IsTimerUp(const int& index);
};

class AVisitorMemory : public Toshi::TObject
{
    TOSHI_DECLARE_CLASS(AVisitorMemory)

public:
    virtual ~AVisitorMemory();

public:
    AVisitorMemory();
    void SeenDinosaur(const AUnit& dinosaur);

private:
    /* 0x04 */ AUnitTypeList m_oUnitTypes;
};

// The parameters of one mini game list and the results that belong to them
class MiniGameParamListNode : public Toshi::TNodeList<MiniGameParamListNode>::TNode, public Toshi::TObject
{
    TOSHI_DECLARE_CLASS(MiniGameParamListNode)

public:
    __declspec(dllexport) MiniGameParamListNode()
        : m_iListID(-1)
        , m_aoParams(10)
        , m_aoResults(10)
        , m_iParamArrayLength(0)
    {
    }
    __declspec(dllexport) virtual ~MiniGameParamListNode()
    {
        m_aoParams.Clear();
        m_aoResults.Clear();
    }

    /* 0x10 */ int m_iListID;                    // name: string "ListID"
    /* 0x14 */ Toshi::TArray<AParams> m_aoParams;   // name: caller (AMiniGameController::AddParam)
    /* 0x24 */ Toshi::TArray<AParams> m_aoResults;  // name: caller (AMiniGameController::AddParam)
    /* 0x34 */ int m_iParamArrayLength;          // name: string "ParamArrayLength"

    // virtual functions in the original vtable order
public:
    virtual bool Serialise(ASaveData&);
    virtual bool Deserialise(ASaveData&);
};

#endif
