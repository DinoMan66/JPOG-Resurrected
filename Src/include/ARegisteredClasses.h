// ARegisteredClasses (SimJP.exe): other registered classes. Only the class registration functions are decompiled so far; members and each
// direct base class (declared as Toshi::TObject, the root of every registered class) are not recovered yet.
#ifndef AREGISTEREDCLASSES_H
#define AREGISTEREDCLASSES_H
#include "APrim.h"
#include "AAwardTrophyEffect.h"
#include "ADrive.h"
#include "ATargetController.h"
#include "TVector.h"
#include "AUnitTimer.h"
#include "ABuildingAnimation.h"
#include "AResearchEffect.h"
#include "AFossilHuntRegionMap.h"
#include "AGUIWidgetDecls.h"
#include "AScrollingState.h"
#include "TObject.h"
#include "TCString.h"
class APrim;

class AActiveUnit;
class AUnit;

using Toshi::TClass;
using Toshi::TObject;

class AAdvisorSystem : public Toshi::TObject
{
    TOSHI_DECLARE_CLASS(AAdvisorSystem)

public:
    AAdvisorSystem();

private:
    /* 0x04 */ unsigned char m_unk04[0x20];
};

class AAutosaveManager : public Toshi::TObject
{
    TOSHI_DECLARE_CLASS(AAutosaveManager)

public:
    AAutosaveManager();

private:
    /* 0x04 */ unsigned char m_unk04[0x38];

public:
    static AAutosaveManager* __stdcall GetInstance();

private:
    static AAutosaveManager* ms_pInstance;
};


class ASaveData;

class ADriveGroup : public Toshi::TObject
{
    TOSHI_DECLARE_CLASS(ADriveGroup)

public:
    ADriveGroup();
    virtual ~ADriveGroup();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual bool Serialise(ASaveData& data);
    virtual bool Deserialise(ASaveData& data);

protected:
    /* 0x04 */ int m_iNumDrives;
    /* 0x08 */ ADrive** m_apDrives;
};

class ABiologicalDriveGroup : public ADriveGroup
{
    TOSHI_DECLARE_CLASS(ABiologicalDriveGroup)

public:
    ABiologicalDriveGroup();

public:
    virtual ~ABiologicalDriveGroup();
};

class ABuildingAnimationSystem : public Toshi::TObject
{
    TOSHI_DECLARE_CLASS(ABuildingAnimationSystem)

public:
    ABuildingAnimationSystem();

private:
    /* 0x04 */ unsigned char m_unk04[0x40];
};

class ACommandDriveGroup : public ADriveGroup
{
    TOSHI_DECLARE_CLASS(ACommandDriveGroup)

public:
    ACommandDriveGroup();

public:
    virtual ~ACommandDriveGroup();

public:
    virtual ADriveValue CalcDriveGroup();
};

class ADefTerritoryDrive : public ADrive
{
    TOSHI_DECLARE_CLASS(ADefTerritoryDrive)

protected:
    virtual float Avail(const AActiveUnit& unit);

public:
    ADefTerritoryDrive();

private:
    /* 0x1C */ unsigned char m_unk1C[4];

public:
    virtual ~ADefTerritoryDrive();
};

class ADefecateDrive : public ADrive
{
    TOSHI_DECLARE_CLASS(ADefecateDrive)

protected:
    virtual float Avail(const AActiveUnit& unit);

public:
    ADefecateDrive();


public:
    virtual ~ADefecateDrive();
};

class APopupHudElement : public Toshi::TObject
{
    TOSHI_DECLARE_CLASS(APopupHudElement)

public:
    APopupHudElement();
    virtual ~APopupHudElement();
};

class ADinoRampageHudElement : public APopupHudElement
{
    TOSHI_DECLARE_CLASS(ADinoRampageHudElement)

public:
    ADinoRampageHudElement();
    virtual ~ADinoRampageHudElement();
};

class ADriveSystem : public Toshi::TObject
{
    TOSHI_DECLARE_CLASS(ADriveSystem)

public:
    ADriveSystem();
    virtual ~ADriveSystem();
    virtual void vf3();
    virtual unsigned char CalcPrimaryDrive();
    virtual void vf5();
    virtual bool Subsume(float urge);
    virtual bool Serialise(ASaveData& data);
    virtual bool Deserialise(ASaveData& data);

private:
    /* 0x04 */ int m_iNumDriveGroups;
    /* 0x08 */ ADriveGroup** m_apDriveGroups;
};

class ADinosaurDriveSystem : public ADriveSystem
{
    TOSHI_DECLARE_CLASS(ADinosaurDriveSystem)

public:
    ADinosaurDriveSystem();

public:
    virtual ~ADinosaurDriveSystem();
};

class ADirectiveDriveGroup : public ADriveGroup
{
    TOSHI_DECLARE_CLASS(ADirectiveDriveGroup)

public:
    ADirectiveDriveGroup();

public:
    virtual ~ADirectiveDriveGroup();

public:
    virtual ADriveValue CalcDriveGroup();
};

class ADummyTask : public Toshi::TObject
{
    TOSHI_DECLARE_CLASS(ADummyTask)

public:
    ADummyTask();

private:
    /* 0x04 */ unsigned char m_unk04[0x28];
};

class AFSMParser : public Toshi::TObject
{
    TOSHI_DECLARE_CLASS(AFSMParser)

public:
    AFSMParser();

private:
    /* 0x04 */ unsigned char m_unk04[0x214C];
};

class AFatalityHudElement : public Toshi::TObject
{
    TOSHI_DECLARE_CLASS(AFatalityHudElement)

public:
    virtual void Trigger();
};

class AFeatureInfo : public Toshi::TObject
{
    TOSHI_DECLARE_CLASS(AFeatureInfo)

public:
    AFeatureInfo();

private:
    /* 0x04 */ unsigned char m_unk04[0x1C];
};

class AFenceBreakHudElement : public APopupHudElement
{
    TOSHI_DECLARE_CLASS(AFenceBreakHudElement)

public:
    AFenceBreakHudElement();

private:
    /* 0x04 */ unsigned char m_unk04[0x24];

public:
    virtual ~AFenceBreakHudElement();
};

class AFossilHuntWorldMap : public AFossilHuntRegionMap
{
    TOSHI_DECLARE_CLASS(AFossilHuntWorldMap)

public:
    static const Toshi::TGUIWidgetInfo* __stdcall GetStaticWidgetInfo();

protected:
    virtual const Toshi::TArray<Toshi::TGUIPropertySpec*>* GetPropertyInfoSet() const;
    virtual const Toshi::TSortedArray<Toshi::TGUIPropertySpec*, Toshi::TGUIPropertySpec::Comparator>* GetPropertyInfoOrderedSet() const;

    static Toshi::TGUIWidgetInfo* ms_widget_info;
    static Toshi::TSortedArray<Toshi::TGUIPropertySpec*, Toshi::TGUIPropertySpec::Comparator>* ms_oPropertySetOrdered;
    static Toshi::TArray<Toshi::TGUIPropertySpec*>* ms_oPropertySet;

public:
    virtual void OnUpdate(float deltaTime);

public:
    AFossilHuntWorldMap();

public:
    virtual bool Deserialise(const PProperties* properties);
};

class AFrontEndController : public Toshi::TObject
{
    TOSHI_DECLARE_CLASS(AFrontEndController)

public:
    AFrontEndController();

private:
    /* 0x04 */ unsigned char m_unk04[0x20];
};

class AGUIMatLibPicture : public Toshi::TObject
{
    TOSHI_DECLARE_CLASS(AGUIMatLibPicture)

public:
    AGUIMatLibPicture();

private:
    /* 0x04 */ unsigned char m_unk04[0x18];
    /* 0x1C */ Toshi::TSpriteShader* m_pShader;
    /* 0x20 */ unsigned char m_unk20[0xC];

public:
    virtual void Create(Toshi::TSpriteShader* shader);
};

class AGUIPicture : public Toshi::TObject
{
    TOSHI_DECLARE_CLASS(AGUIPicture)

public:
    Toshi::TCString& GetFileName();

private:
    /* 0x04 */ unsigned char m_unk04[0x10];
    /* 0x14 */ Toshi::TCString m_oFileName;
};

class AGUIRenderModel : public Toshi::TObject
{
    TOSHI_DECLARE_CLASS(AGUIRenderModel)

public:
    static const Toshi::TGUIWidgetInfo* __stdcall GetStaticWidgetInfo();

protected:
    virtual const Toshi::TArray<Toshi::TGUIPropertySpec*>* GetPropertyInfoSet() const;
    virtual const Toshi::TSortedArray<Toshi::TGUIPropertySpec*, Toshi::TGUIPropertySpec::Comparator>* GetPropertyInfoOrderedSet() const;

    static Toshi::TGUIWidgetInfo* ms_widget_info;
    static Toshi::TSortedArray<Toshi::TGUIPropertySpec*, Toshi::TGUIPropertySpec::Comparator>* ms_oPropertySetOrdered;
    static Toshi::TArray<Toshi::TGUIPropertySpec*>* ms_oPropertySet;

public:
    void SetViewAngle(float angle);
    void SetViewRadius(float radius);

protected:
    void UpdateCameraSettings();

private:
    /* 0x04 */ unsigned char m_unk04[0xD8];
    /* 0xDC */ float m_fViewAngle;
    /* 0xE0 */ float m_fViewRadius;
    /* 0xE4 */ unsigned char m_unkE4[0x4];
    /* 0xE8 */ Toshi::TVector3 m_oModelOffset;

public:
    void SetModelOffset(const Toshi::TVector3& offset);
};

class AGUITempAudioContext : public Toshi::TObject
{
    TOSHI_DECLARE_CLASS(AGUITempAudioContext)

public:
    AGUITempAudioContext();
};

class AGUITempSoundFactory : public Toshi::TObject
{
    TOSHI_DECLARE_CLASS(AGUITempSoundFactory)

public:
    AGUITempSoundFactory();

private:
    /* 0x04 */ unsigned char m_unk04[0x10];
};

class AGUITextureFactory : public Toshi::TObject
{
    TOSHI_DECLARE_CLASS(AGUITextureFactory)

public:
    AGUITextureFactory();

private:
    /* 0x04 */ unsigned char m_unk04[0x1C];
};

class AGeomTemplate : public Toshi::TObject
{
    TOSHI_DECLARE_CLASS(AGeomTemplate)

public:
    AGeomTemplate();

private:
    /* 0x04 */ unsigned char m_unk04[0x24];
};

class AGeomTemplateInstance : public Toshi::TObject
{
    TOSHI_DECLARE_CLASS(AGeomTemplateInstance)

public:
    AGeomTemplateInstance();

private:
    /* 0x04 */ unsigned char m_unk04[0x64];

private:
    void UpdateBoneGeom();

public:
    virtual void UpdateGeom();
};

class AGfxTuneStrata : public AScrollingState
{
    TOSHI_DECLARE_CLASS(AGfxTuneStrata)

public:
    virtual void OnDeactivate();
};

class AHumanBioDriveGroup : public ADriveGroup
{
    TOSHI_DECLARE_CLASS(AHumanBioDriveGroup)

public:
    AHumanBioDriveGroup();

public:
    virtual ~AHumanBioDriveGroup();
};

class AHumanDriveSystem : public ADriveSystem
{
    TOSHI_DECLARE_CLASS(AHumanDriveSystem)

public:
    AHumanDriveSystem();

public:
    virtual ~AHumanDriveSystem();
};

class AHumanPsychDriveGroup : public ADriveGroup
{
    TOSHI_DECLARE_CLASS(AHumanPsychDriveGroup)

public:
    AHumanPsychDriveGroup();

public:
    virtual ~AHumanPsychDriveGroup();
};

class AHungerDrive : public ADrive
{
    TOSHI_DECLARE_CLASS(AHungerDrive)

public:
    AHungerDrive();


public:
    virtual ~AHungerDrive();
};

class AInteriorSpecialPath : public Toshi::TObject
{
    TOSHI_DECLARE_CLASS(AInteriorSpecialPath)

public:
    AInteriorSpecialPath();

private:
    /* 0x04 */ unsigned char m_unk04[0x1C];
};

class AInteriorSpecialPathData : public Toshi::TObject
{
    TOSHI_DECLARE_CLASS(AInteriorSpecialPathData)

public:
    AInteriorSpecialPathData();

private:
    /* 0x04 */ unsigned char m_unk04[0x44];

public:
    virtual const Toshi::TClass& GetPathClass();
};

class AKinematicsObstruction : public Toshi::TObject
{
    TOSHI_DECLARE_CLASS(AKinematicsObstruction)

public:
    AKinematicsObstruction();
    virtual ~AKinematicsObstruction();
};

class AKinematicsObstructionCircle : public AKinematicsObstruction
{
    TOSHI_DECLARE_CLASS(AKinematicsObstructionCircle)

public:
    AKinematicsObstructionCircle();

private:
    /* 0x04 */ unsigned char m_unk04[0x14];

public:
    virtual ~AKinematicsObstructionCircle();
};

class AMissionParser : public Toshi::TObject
{
    TOSHI_DECLARE_CLASS(AMissionParser)

public:
    AMissionParser();

private:
    /* 0x04 */ unsigned char m_unk04[0x215C];
};

class AMusterDrive : public ADrive
{
    TOSHI_DECLARE_CLASS(AMusterDrive)

protected:
    virtual float Need(const AActiveUnit& unit);

public:
    AMusterDrive();


public:
    virtual ~AMusterDrive();
};

class AMusterTrigger : public Toshi::TObject
{
    TOSHI_DECLARE_CLASS(AMusterTrigger)

public:
    AMusterTrigger();

private:
    /* 0x04 */ unsigned char m_unk04[0xA4];
};

class APointerController : public ATargetController
{
    TOSHI_DECLARE_CLASS(APointerController)

public:
    APointerController();

private:
    /* 0x04 */ unsigned char m_unk04[0x20];

public:
    virtual ~APointerController();
};

class APrimPlugin : public APrim
{
    TOSHI_DECLARE_CLASS(APrimPlugin)

public:
    virtual bool IsPrimIntersectSupported(APrim const*) const;

public:
    __declspec(dllexport) virtual ~APrimPlugin() {}
};

class APrimWallManagerPlugin : public APrimPlugin
{
    TOSHI_DECLARE_CLASS(APrimWallManagerPlugin)

public:
    APrimWallManagerPlugin();

private:
    /* 0x08 */ unsigned char m_unk08[0x204];

public:
    virtual ~APrimWallManagerPlugin();

public:
    virtual void GetBoundingSphere(Toshi::TSphere& sphere) const;
};

class APsychologicalDriveGroup : public ADriveGroup
{
    TOSHI_DECLARE_CLASS(APsychologicalDriveGroup)

public:
    APsychologicalDriveGroup();

public:
    virtual ~APsychologicalDriveGroup();
};

class AResearchBuildUnitEffect : public AResearchEffect
{
    TOSHI_DECLARE_CLASS(AResearchBuildUnitEffect)

public:
    virtual ~AResearchBuildUnitEffect();

private:
    /* 0x10 */ int m_unk10;
};

class AResearchFeatureEffect : public AResearchEffect
{
    TOSHI_DECLARE_CLASS(AResearchFeatureEffect)

public:
    virtual ~AResearchFeatureEffect();
};

class ARoadPairInteractionNode : public Toshi::TObject
{
    TOSHI_DECLARE_CLASS(ARoadPairInteractionNode)
};

class ARoadRestAddonInteraction : public Toshi::TObject
{
    TOSHI_DECLARE_CLASS(ARoadRestAddonInteraction)
};

class ARoadRestAddonInteractionNode : public Toshi::TObject
{
    TOSHI_DECLARE_CLASS(ARoadRestAddonInteractionNode)
};

class ASedateDrive : public ADrive
{
    TOSHI_DECLARE_CLASS(ASedateDrive)

protected:
    virtual float Avail(const AActiveUnit& unit);

public:
    ASedateDrive();


public:
    virtual ~ASedateDrive();
};

class ASelfPreservationDriveGroup : public ADriveGroup
{
    TOSHI_DECLARE_CLASS(ASelfPreservationDriveGroup)

public:
    ASelfPreservationDriveGroup();

public:
    virtual ~ASelfPreservationDriveGroup();
};

class ASickDrive : public ADrive
{
    TOSHI_DECLARE_CLASS(ASickDrive)

protected:
    virtual float Avail(const AActiveUnit& unit);

public:
    ASickDrive();


public:
    virtual ~ASickDrive();
};

class ASimpleAnimation : public ABuildingAnimation
{
    TOSHI_DECLARE_CLASS(ASimpleAnimation)

public:
    ASimpleAnimation();

private:
    /* 0x0C */ Toshi::TPCString m_oAnimation;
    /* 0x10 */ unsigned char m_ucFlags;
    /* 0x11 */ unsigned char m_unk11[3];

public:
    virtual void Play();

public:
    virtual void Stop();
};

class ASteer;

class ASingleAnimInteraction : public Toshi::TObject
{
    TOSHI_DECLARE_CLASS(ASingleAnimInteraction)
};

class ASteerInteraction : public Toshi::TObject
{
    TOSHI_DECLARE_CLASS(ASteerInteraction)

public:
    virtual void CancelInteraction(ASteer* steer);

protected:
    /* 0x04 */ unsigned char m_unk04[0x8];
};

class ASteerInteractionManager : public Toshi::TObject
{
    TOSHI_DECLARE_CLASS(ASteerInteractionManager)

public:
    ASteerInteractionManager();

private:
    /* 0x04 */ unsigned char m_unk04[0x28];
};

class ATerritoryDrive : public ADrive
{
    TOSHI_DECLARE_CLASS(ATerritoryDrive)

protected:
    virtual float Need(const AActiveUnit& unit);

public:
    ATerritoryDrive();


public:
    virtual ~ATerritoryDrive();
};

class AThirstDrive : public ADrive
{
    TOSHI_DECLARE_CLASS(AThirstDrive)

public:
    AThirstDrive();


public:
    virtual ~AThirstDrive();
};

class ATornadoHudElement : public APopupHudElement
{
    TOSHI_DECLARE_CLASS(ATornadoHudElement)

public:
    ATornadoHudElement();
    virtual ~ATornadoHudElement();
};

class AUnitTimers : public Toshi::TObject
{
    TOSHI_DECLARE_CLASS(AUnitTimers)

public:
    AUnitTimers();

private:
    /* 0x04 */ AUnitTimer m_aTimers[10];

public:
    float GetTimerLife(const int& index);
    float GetTimerStart(const int& index);
    bool IsTimerUp(const int& index);
};

class AUnitTypeList : public Toshi::TObject
{
    TOSHI_DECLARE_CLASS(AUnitTypeList)

public:
    AUnitTypeList();

private:
    /* 0x04 */ unsigned char m_unk04[0x10];

public:
    void AddUnitType(const class AUnit& unit);
    void AddUnitType(const Toshi::TClass& unitClass);
};

class AVisitorMemory : public Toshi::TObject
{
    TOSHI_DECLARE_CLASS(AVisitorMemory)

public:
    AVisitorMemory();

private:
    /* 0x04 */ unsigned char m_unk04[0x14];
};

class AWeatherHudElement : public Toshi::TObject
{
    TOSHI_DECLARE_CLASS(AWeatherHudElement)

public:
    AWeatherHudElement();

private:
    /* 0x04 */ unsigned char m_unk04[0x48];
};

class MiniGameParamListNode : public Toshi::TObject
{
    TOSHI_DECLARE_CLASS(MiniGameParamListNode)
};

#endif
