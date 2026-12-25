// ARegisteredClasses: class registration functions of other registered classes.
#include "APrim.h"
#include "AMissionParser.h"
#include "ARegisteredClasses.h"
#include "AMiniGameState.h"
#include "TNewDelete.h"
#include "AApplication.h"
#include "ARootTask.h"
#include "ASoundManager.h"
#include "AActiveUnit.h"
#include "ARoadAddonInteraction.h"

void __stdcall AAdvisorSystem::DeinitialiseStatic()
{
}

void __stdcall AAdvisorSystem::InitialiseStatic()
{
}

TClass& AAdvisorSystem::GetClass() const
{
    return m_sClass;
}

void __stdcall AAutosaveManager::DeinitialiseStatic()
{
}

void __stdcall AAutosaveManager::InitialiseStatic()
{
}

TClass& AAutosaveManager::GetClass() const
{
    return m_sClass;
}

TOSHI_DEFINE_CLASS_FUNCTIONS(AAwardEffect)

void __stdcall ABiologicalDriveGroup::DeinitialiseStatic()
{
}

void __stdcall ABiologicalDriveGroup::InitialiseStatic()
{
}

TClass& ABiologicalDriveGroup::GetClass() const
{
    return m_sClass;
}

void __stdcall ABuildingAnimationSystem::DeinitialiseStatic()
{
}

void __stdcall ABuildingAnimationSystem::InitialiseStatic()
{
}

TClass& ABuildingAnimationSystem::GetClass() const
{
    return m_sClass;
}

void __stdcall ACommandDriveGroup::DeinitialiseStatic()
{
}

void __stdcall ACommandDriveGroup::InitialiseStatic()
{
}

TClass& ACommandDriveGroup::GetClass() const
{
    return m_sClass;
}

void __stdcall ADefTerritoryDrive::DeinitialiseStatic()
{
}

void __stdcall ADefTerritoryDrive::InitialiseStatic()
{
}

TClass& ADefTerritoryDrive::GetClass() const
{
    return m_sClass;
}

void __stdcall ADefecateDrive::DeinitialiseStatic()
{
}

void __stdcall ADefecateDrive::InitialiseStatic()
{
}

TClass& ADefecateDrive::GetClass() const
{
    return m_sClass;
}

TOSHI_DEFINE_CLASS_FUNCTIONS(ADinoRampageHudElement)

void __stdcall ADinosaurDriveSystem::DeinitialiseStatic()
{
}

void __stdcall ADinosaurDriveSystem::InitialiseStatic()
{
}

TClass& ADinosaurDriveSystem::GetClass() const
{
    return m_sClass;
}

void __stdcall ADirectiveDriveGroup::DeinitialiseStatic()
{
}

void __stdcall ADirectiveDriveGroup::InitialiseStatic()
{
}

TClass& ADirectiveDriveGroup::GetClass() const
{
    return m_sClass;
}

TOSHI_DEFINE_CLASS_FUNCTIONS(ADriveGroup)

TOSHI_DEFINE_CLASS_FUNCTIONS(ADriveSystem)

void __stdcall ADummyTask::DeinitialiseStatic()
{
}

void __stdcall ADummyTask::InitialiseStatic()
{
}

TClass& ADummyTask::GetClass() const
{
    return m_sClass;
}

void __stdcall AFSMParser::DeinitialiseStatic()
{
}

void __stdcall AFSMParser::InitialiseStatic()
{
}

TClass& AFSMParser::GetClass() const
{
    return m_sClass;
}

TOSHI_DEFINE_CLASS_FUNCTIONS(AFatalityHudElement)

void __stdcall AFeatureInfo::DeinitialiseStatic()
{
}

void __stdcall AFeatureInfo::InitialiseStatic()
{
}

TClass& AFeatureInfo::GetClass() const
{
    return m_sClass;
}

void __stdcall AFenceBreakHudElement::DeinitialiseStatic()
{
}

void __stdcall AFenceBreakHudElement::InitialiseStatic()
{
}

TClass& AFenceBreakHudElement::GetClass() const
{
    return m_sClass;
}

TClass& AFossilHuntWorldMap::GetClass() const
{
    return m_sClass;
}

void __stdcall AFrontEndController::DeinitialiseStatic()
{
}

void __stdcall AFrontEndController::InitialiseStatic()
{
}

TClass& AFrontEndController::GetClass() const
{
    return m_sClass;
}

void __stdcall AGUIMatLibPicture::DeinitialiseStatic()
{
}

void __stdcall AGUIMatLibPicture::InitialiseStatic()
{
}

TClass& AGUIMatLibPicture::GetClass() const
{
    return m_sClass;
}

TOSHI_DEFINE_CLASS_FUNCTIONS(AGUIPicture)

TClass& AGUIRenderModel::GetClass() const
{
    return m_sClass;
}

AGUITempAudioContext::AGUITempAudioContext()
{
}

AGUITempAudioContext::~AGUITempAudioContext()
{
}

void AGUITempAudioContext::PlaySound(short sound)
{
    if (sound >= 0)
        g_oApplication.GetRootTask()->GetSoundSystem()->PlaySound(sound);
}

void __stdcall AGUITempAudioContext::DeinitialiseStatic()
{
}

void __stdcall AGUITempAudioContext::InitialiseStatic()
{
}

TClass& AGUITempAudioContext::GetClass() const
{
    return m_sClass;
}

void __stdcall AGUITempSoundFactory::DeinitialiseStatic()
{
}

void __stdcall AGUITempSoundFactory::InitialiseStatic()
{
}

TClass& AGUITempSoundFactory::GetClass() const
{
    return m_sClass;
}

void __stdcall AGUITextureFactory::DeinitialiseStatic()
{
}

void __stdcall AGUITextureFactory::InitialiseStatic()
{
}

TClass& AGUITextureFactory::GetClass() const
{
    return m_sClass;
}

void __stdcall AGeomTemplate::DeinitialiseStatic()
{
}

void __stdcall AGeomTemplate::InitialiseStatic()
{
}

TClass& AGeomTemplate::GetClass() const
{
    return m_sClass;
}

void __stdcall AGeomTemplateInstance::DeinitialiseStatic()
{
}

void __stdcall AGeomTemplateInstance::InitialiseStatic()
{
}

TClass& AGeomTemplateInstance::GetClass() const
{
    return m_sClass;
}

TOSHI_DEFINE_CLASS_FUNCTIONS(AGfxTuneStrata)

void __stdcall AHumanBioDriveGroup::DeinitialiseStatic()
{
}

void __stdcall AHumanBioDriveGroup::InitialiseStatic()
{
}

TClass& AHumanBioDriveGroup::GetClass() const
{
    return m_sClass;
}

void __stdcall AHumanDriveSystem::DeinitialiseStatic()
{
}

void __stdcall AHumanDriveSystem::InitialiseStatic()
{
}

TClass& AHumanDriveSystem::GetClass() const
{
    return m_sClass;
}

void __stdcall AHumanPsychDriveGroup::DeinitialiseStatic()
{
}

void __stdcall AHumanPsychDriveGroup::InitialiseStatic()
{
}

TClass& AHumanPsychDriveGroup::GetClass() const
{
    return m_sClass;
}

void __stdcall AHungerDrive::DeinitialiseStatic()
{
}

void __stdcall AHungerDrive::InitialiseStatic()
{
}

TClass& AHungerDrive::GetClass() const
{
    return m_sClass;
}

void __stdcall AInteriorSpecialPath::DeinitialiseStatic()
{
}

void __stdcall AInteriorSpecialPath::InitialiseStatic()
{
}

TClass& AInteriorSpecialPath::GetClass() const
{
    return m_sClass;
}

void __stdcall AInteriorSpecialPathData::DeinitialiseStatic()
{
}

void __stdcall AInteriorSpecialPathData::InitialiseStatic()
{
}

TClass& AInteriorSpecialPathData::GetClass() const
{
    return m_sClass;
}

TOSHI_DEFINE_CLASS_FUNCTIONS(AKinematicsObstruction)

void __stdcall AKinematicsObstructionCircle::DeinitialiseStatic()
{
}

void __stdcall AKinematicsObstructionCircle::InitialiseStatic()
{
}

TClass& AKinematicsObstructionCircle::GetClass() const
{
    return m_sClass;
}

void __stdcall AMiniGameMouseHudElement::DeinitialiseStatic()
{
}

void __stdcall AMiniGameMouseHudElement::InitialiseStatic()
{
}

TClass& AMiniGameMouseHudElement::GetClass() const
{
    return m_sClass;
}

void __stdcall AMiniGameMsgHudElement::DeinitialiseStatic()
{
}

void __stdcall AMiniGameMsgHudElement::InitialiseStatic()
{
}

TClass& AMiniGameMsgHudElement::GetClass() const
{
    return m_sClass;
}

void __stdcall AMissionParser::DeinitialiseStatic()
{
}

void __stdcall AMissionParser::InitialiseStatic()
{
}

TClass& AMissionParser::GetClass() const
{
    return m_sClass;
}

void __stdcall AMusterDrive::DeinitialiseStatic()
{
}

void __stdcall AMusterDrive::InitialiseStatic()
{
}

TClass& AMusterDrive::GetClass() const
{
    return m_sClass;
}

void __stdcall AMusterTrigger::DeinitialiseStatic()
{
}

void __stdcall AMusterTrigger::InitialiseStatic()
{
}

TClass& AMusterTrigger::GetClass() const
{
    return m_sClass;
}

void __stdcall APointerController::DeinitialiseStatic()
{
}

void __stdcall APointerController::InitialiseStatic()
{
}

TClass& APointerController::GetClass() const
{
    return m_sClass;
}

TOSHI_DEFINE_CLASS_FUNCTIONS(APopupHudElement)

TOSHI_DEFINE_CLASS_FUNCTIONS(APrimPlugin)

void __stdcall APrimWallManagerPlugin::DeinitialiseStatic()
{
}

void __stdcall APrimWallManagerPlugin::InitialiseStatic()
{
}

TClass& APrimWallManagerPlugin::GetClass() const
{
    return m_sClass;
}

void __stdcall APsychologicalDriveGroup::DeinitialiseStatic()
{
}

void __stdcall APsychologicalDriveGroup::InitialiseStatic()
{
}

TClass& APsychologicalDriveGroup::GetClass() const
{
    return m_sClass;
}

void __stdcall AResearchBuildUnitEffect::DeinitialiseStatic()
{
}

void __stdcall AResearchBuildUnitEffect::InitialiseStatic()
{
}

TClass& AResearchBuildUnitEffect::GetClass() const
{
    return m_sClass;
}

void __stdcall AResearchFeatureEffect::DeinitialiseStatic()
{
}

void __stdcall AResearchFeatureEffect::InitialiseStatic()
{
}

TClass& AResearchFeatureEffect::GetClass() const
{
    return m_sClass;
}

void __stdcall ARoadPairInteractionNode::DeinitialiseStatic()
{
}

void __stdcall ARoadPairInteractionNode::InitialiseStatic()
{
}

TClass& ARoadPairInteractionNode::GetClass() const
{
    return m_sClass;
}

TOSHI_DEFINE_CLASS_FUNCTIONS(ARoadRestAddonInteraction)

void __stdcall ARoadRestAddonInteractionNode::DeinitialiseStatic()
{
}

void __stdcall ARoadRestAddonInteractionNode::InitialiseStatic()
{
}

TClass& ARoadRestAddonInteractionNode::GetClass() const
{
    return m_sClass;
}

void __stdcall ASedateDrive::DeinitialiseStatic()
{
}

void __stdcall ASedateDrive::InitialiseStatic()
{
}

TClass& ASedateDrive::GetClass() const
{
    return m_sClass;
}

void __stdcall ASelfPreservationDriveGroup::DeinitialiseStatic()
{
}

void __stdcall ASelfPreservationDriveGroup::InitialiseStatic()
{
}

TClass& ASelfPreservationDriveGroup::GetClass() const
{
    return m_sClass;
}

void __stdcall ASickDrive::DeinitialiseStatic()
{
}

void __stdcall ASickDrive::InitialiseStatic()
{
}

TClass& ASickDrive::GetClass() const
{
    return m_sClass;
}

void __stdcall ASimpleAnimation::DeinitialiseStatic()
{
}

void __stdcall ASimpleAnimation::InitialiseStatic()
{
}

TClass& ASimpleAnimation::GetClass() const
{
    return m_sClass;
}

TOSHI_DEFINE_CLASS_FUNCTIONS(ASingleAnimInteraction)

TOSHI_DEFINE_CLASS_FUNCTIONS(ASteerInteraction)

void __stdcall ASteerInteractionManager::DeinitialiseStatic()
{
}

void __stdcall ASteerInteractionManager::InitialiseStatic()
{
}

TClass& ASteerInteractionManager::GetClass() const
{
    return m_sClass;
}

void __stdcall ATerritoryDrive::DeinitialiseStatic()
{
}

void __stdcall ATerritoryDrive::InitialiseStatic()
{
}

TClass& ATerritoryDrive::GetClass() const
{
    return m_sClass;
}

void __stdcall AThirstDrive::DeinitialiseStatic()
{
}

void __stdcall AThirstDrive::InitialiseStatic()
{
}

TClass& AThirstDrive::GetClass() const
{
    return m_sClass;
}

TOSHI_DEFINE_CLASS_FUNCTIONS(ATornadoHudElement)

void __stdcall AUnitTimers::DeinitialiseStatic()
{
}

void __stdcall AUnitTimers::InitialiseStatic()
{
}

TClass& AUnitTimers::GetClass() const
{
    return m_sClass;
}

void __stdcall AUnitTypeList::DeinitialiseStatic()
{
}

void __stdcall AUnitTypeList::InitialiseStatic()
{
}

TClass& AUnitTypeList::GetClass() const
{
    return m_sClass;
}

void AVisitorMemory::SeenDinosaur(const AUnit& dinosaur)
{
    m_oUnitTypes.AddUnitType(dinosaur);
}

void __stdcall AVisitorMemory::DeinitialiseStatic()
{
}

void __stdcall AVisitorMemory::InitialiseStatic()
{
}

TClass& AVisitorMemory::GetClass() const
{
    return m_sClass;
}

void __stdcall AWeatherHudElement::DeinitialiseStatic()
{
}

void __stdcall AWeatherHudElement::InitialiseStatic()
{
}

TClass& AWeatherHudElement::GetClass() const
{
    return m_sClass;
}

void __stdcall MiniGameParamListNode::DeinitialiseStatic()
{
}

void __stdcall MiniGameParamListNode::InitialiseStatic()
{
}

TClass& MiniGameParamListNode::GetClass() const
{
    return m_sClass;
}

Toshi::TObject* __stdcall AFeatureInfo::CreateObjectInPlace(void* memory)
{
    return new (memory) AFeatureInfo;
}

Toshi::TObject* __stdcall AFeatureInfo::CreateObject()
{
    return new AFeatureInfo;
}

Toshi::TObject* __stdcall ADummyTask::CreateObjectInPlace(void* memory)
{
    return new (memory) ADummyTask;
}

Toshi::TObject* __stdcall ADummyTask::CreateObject()
{
    return new ADummyTask;
}

Toshi::TObject* __stdcall AFrontEndController::CreateObjectInPlace(void* memory)
{
    return new (memory) AFrontEndController;
}

Toshi::TObject* __stdcall AFrontEndController::CreateObject()
{
    return new AFrontEndController;
}

Toshi::TObject* __stdcall AUnitTimers::CreateObjectInPlace(void* memory)
{
    return new (memory) AUnitTimers;
}

Toshi::TObject* __stdcall AUnitTimers::CreateObject()
{
    return new AUnitTimers;
}

Toshi::TObject* __stdcall ABuildingAnimationSystem::CreateObjectInPlace(void* memory)
{
    return new (memory) ABuildingAnimationSystem;
}

Toshi::TObject* __stdcall ABuildingAnimationSystem::CreateObject()
{
    return new ABuildingAnimationSystem;
}

Toshi::TObject* __stdcall ASimpleAnimation::CreateObjectInPlace(void* memory)
{
    return new (memory) ASimpleAnimation;
}

Toshi::TObject* __stdcall ASimpleAnimation::CreateObject()
{
    return new ASimpleAnimation;
}

Toshi::TObject* __stdcall APointerController::CreateObjectInPlace(void* memory)
{
    return new (memory) APointerController;
}

Toshi::TObject* __stdcall APointerController::CreateObject()
{
    return new APointerController;
}

Toshi::TObject* __stdcall AFenceBreakHudElement::CreateObjectInPlace(void* memory)
{
    return new (memory) AFenceBreakHudElement;
}

Toshi::TObject* __stdcall AFenceBreakHudElement::CreateObject()
{
    return new AFenceBreakHudElement;
}

Toshi::TObject* __stdcall AWeatherHudElement::CreateObjectInPlace(void* memory)
{
    return new (memory) AWeatherHudElement;
}

Toshi::TObject* __stdcall AWeatherHudElement::CreateObject()
{
    return new AWeatherHudElement;
}

Toshi::TObject* __stdcall AAutosaveManager::CreateObjectInPlace(void* memory)
{
    return new (memory) AAutosaveManager;
}

Toshi::TObject* __stdcall AAutosaveManager::CreateObject()
{
    return new AAutosaveManager;
}

Toshi::TObject* __stdcall AAdvisorSystem::CreateObjectInPlace(void* memory)
{
    return new (memory) AAdvisorSystem;
}

Toshi::TObject* __stdcall AAdvisorSystem::CreateObject()
{
    return new AAdvisorSystem;
}

Toshi::TObject* __stdcall ADinosaurDriveSystem::CreateObjectInPlace(void* memory)
{
    return new (memory) ADinosaurDriveSystem;
}

Toshi::TObject* __stdcall ADinosaurDriveSystem::CreateObject()
{
    return new ADinosaurDriveSystem;
}

Toshi::TObject* __stdcall AHumanDriveSystem::CreateObjectInPlace(void* memory)
{
    return new (memory) AHumanDriveSystem;
}

Toshi::TObject* __stdcall AHumanDriveSystem::CreateObject()
{
    return new AHumanDriveSystem;
}

Toshi::TObject* __stdcall ABiologicalDriveGroup::CreateObjectInPlace(void* memory)
{
    return new (memory) ABiologicalDriveGroup;
}

Toshi::TObject* __stdcall ABiologicalDriveGroup::CreateObject()
{
    return new ABiologicalDriveGroup;
}

Toshi::TObject* __stdcall ACommandDriveGroup::CreateObjectInPlace(void* memory)
{
    return new (memory) ACommandDriveGroup;
}

Toshi::TObject* __stdcall ACommandDriveGroup::CreateObject()
{
    return new ACommandDriveGroup;
}

Toshi::TObject* __stdcall ADirectiveDriveGroup::CreateObjectInPlace(void* memory)
{
    return new (memory) ADirectiveDriveGroup;
}

Toshi::TObject* __stdcall ADirectiveDriveGroup::CreateObject()
{
    return new ADirectiveDriveGroup;
}

Toshi::TObject* __stdcall AHumanBioDriveGroup::CreateObjectInPlace(void* memory)
{
    return new (memory) AHumanBioDriveGroup;
}

Toshi::TObject* __stdcall AHumanBioDriveGroup::CreateObject()
{
    return new AHumanBioDriveGroup;
}

Toshi::TObject* __stdcall AHumanPsychDriveGroup::CreateObjectInPlace(void* memory)
{
    return new (memory) AHumanPsychDriveGroup;
}

Toshi::TObject* __stdcall AHumanPsychDriveGroup::CreateObject()
{
    return new AHumanPsychDriveGroup;
}

Toshi::TObject* __stdcall APsychologicalDriveGroup::CreateObjectInPlace(void* memory)
{
    return new (memory) APsychologicalDriveGroup;
}

Toshi::TObject* __stdcall APsychologicalDriveGroup::CreateObject()
{
    return new APsychologicalDriveGroup;
}

Toshi::TObject* __stdcall ASelfPreservationDriveGroup::CreateObjectInPlace(void* memory)
{
    return new (memory) ASelfPreservationDriveGroup;
}

Toshi::TObject* __stdcall ASelfPreservationDriveGroup::CreateObject()
{
    return new ASelfPreservationDriveGroup;
}

Toshi::TObject* __stdcall ADefecateDrive::CreateObjectInPlace(void* memory)
{
    return new (memory) ADefecateDrive;
}

Toshi::TObject* __stdcall ADefecateDrive::CreateObject()
{
    return new ADefecateDrive;
}

Toshi::TObject* __stdcall ADefTerritoryDrive::CreateObjectInPlace(void* memory)
{
    return new (memory) ADefTerritoryDrive;
}

Toshi::TObject* __stdcall ADefTerritoryDrive::CreateObject()
{
    return new ADefTerritoryDrive;
}

Toshi::TObject* __stdcall AHungerDrive::CreateObjectInPlace(void* memory)
{
    return new (memory) AHungerDrive;
}

Toshi::TObject* __stdcall AHungerDrive::CreateObject()
{
    return new AHungerDrive;
}

Toshi::TObject* __stdcall AMusterDrive::CreateObjectInPlace(void* memory)
{
    return new (memory) AMusterDrive;
}

Toshi::TObject* __stdcall AMusterDrive::CreateObject()
{
    return new AMusterDrive;
}

Toshi::TObject* __stdcall ASedateDrive::CreateObjectInPlace(void* memory)
{
    return new (memory) ASedateDrive;
}

Toshi::TObject* __stdcall ASedateDrive::CreateObject()
{
    return new ASedateDrive;
}

Toshi::TObject* __stdcall ASickDrive::CreateObjectInPlace(void* memory)
{
    return new (memory) ASickDrive;
}

Toshi::TObject* __stdcall ASickDrive::CreateObject()
{
    return new ASickDrive;
}

Toshi::TObject* __stdcall ATerritoryDrive::CreateObjectInPlace(void* memory)
{
    return new (memory) ATerritoryDrive;
}

Toshi::TObject* __stdcall ATerritoryDrive::CreateObject()
{
    return new ATerritoryDrive;
}

Toshi::TObject* __stdcall AThirstDrive::CreateObjectInPlace(void* memory)
{
    return new (memory) AThirstDrive;
}

Toshi::TObject* __stdcall AThirstDrive::CreateObject()
{
    return new AThirstDrive;
}

Toshi::TObject* __stdcall AInteriorSpecialPath::CreateObjectInPlace(void* memory)
{
    return new (memory) AInteriorSpecialPath;
}

Toshi::TObject* __stdcall AInteriorSpecialPath::CreateObject()
{
    return new AInteriorSpecialPath;
}

Toshi::TObject* __stdcall AInteriorSpecialPathData::CreateObjectInPlace(void* memory)
{
    return new (memory) AInteriorSpecialPathData;
}

Toshi::TObject* __stdcall AInteriorSpecialPathData::CreateObject()
{
    return new AInteriorSpecialPathData;
}

Toshi::TObject* __stdcall AKinematicsObstructionCircle::CreateObjectInPlace(void* memory)
{
    return new (memory) AKinematicsObstructionCircle;
}

Toshi::TObject* __stdcall AKinematicsObstructionCircle::CreateObject()
{
    return new AKinematicsObstructionCircle;
}

Toshi::TObject* __stdcall ASteerInteractionManager::CreateObjectInPlace(void* memory)
{
    return new (memory) ASteerInteractionManager;
}

Toshi::TObject* __stdcall ASteerInteractionManager::CreateObject()
{
    return new ASteerInteractionManager;
}

Toshi::TObject* __stdcall AGeomTemplateInstance::CreateObjectInPlace(void* memory)
{
    return new (memory) AGeomTemplateInstance;
}

Toshi::TObject* __stdcall AGeomTemplateInstance::CreateObject()
{
    return new AGeomTemplateInstance;
}

Toshi::TObject* __stdcall AGeomTemplate::CreateObjectInPlace(void* memory)
{
    return new (memory) AGeomTemplate;
}

Toshi::TObject* __stdcall AGeomTemplate::CreateObject()
{
    return new AGeomTemplate;
}

Toshi::TObject* __stdcall APrimWallManagerPlugin::CreateObjectInPlace(void* memory)
{
    return new (memory) APrimWallManagerPlugin;
}

Toshi::TObject* __stdcall APrimWallManagerPlugin::CreateObject()
{
    return new APrimWallManagerPlugin;
}

Toshi::TObject* __stdcall AFSMParser::CreateObjectInPlace(void* memory)
{
    return new (memory) AFSMParser;
}

Toshi::TObject* __stdcall AFSMParser::CreateObject()
{
    return new AFSMParser;
}

Toshi::TObject* __stdcall AUnitTypeList::CreateObjectInPlace(void* memory)
{
    return new (memory) AUnitTypeList;
}

Toshi::TObject* __stdcall AUnitTypeList::CreateObject()
{
    return new AUnitTypeList;
}

Toshi::TObject* __stdcall AVisitorMemory::CreateObjectInPlace(void* memory)
{
    return new (memory) AVisitorMemory;
}

Toshi::TObject* __stdcall AVisitorMemory::CreateObject()
{
    return new AVisitorMemory;
}

Toshi::TObject* __stdcall AGUIMatLibPicture::CreateObjectInPlace(void* memory)
{
    return new (memory) AGUIMatLibPicture;
}

Toshi::TObject* __stdcall AGUIMatLibPicture::CreateObject()
{
    return new AGUIMatLibPicture;
}

Toshi::TObject* __stdcall AGUITempAudioContext::CreateObjectInPlace(void* memory)
{
    return new (memory) AGUITempAudioContext;
}

Toshi::TObject* __stdcall AGUITempAudioContext::CreateObject()
{
    return new AGUITempAudioContext;
}

Toshi::TObject* __stdcall AGUITempSoundFactory::CreateObjectInPlace(void* memory)
{
    return new (memory) AGUITempSoundFactory;
}

Toshi::TObject* __stdcall AGUITempSoundFactory::CreateObject()
{
    return new AGUITempSoundFactory;
}

Toshi::TObject* __stdcall AGUITextureFactory::CreateObjectInPlace(void* memory)
{
    return new (memory) AGUITextureFactory;
}

Toshi::TObject* __stdcall AGUITextureFactory::CreateObject()
{
    return new AGUITextureFactory;
}

Toshi::TObject* __stdcall AMissionParser::CreateObjectInPlace(void* memory)
{
    return new (memory) AMissionParser;
}

Toshi::TObject* __stdcall AMissionParser::CreateObject()
{
    return new AMissionParser;
}

Toshi::TObject* __stdcall AMusterTrigger::CreateObjectInPlace(void* memory)
{
    return new (memory) AMusterTrigger;
}

Toshi::TObject* __stdcall AMusterTrigger::CreateObject()
{
    return new AMusterTrigger;
}

void AGfxTuneStrata::OnDeactivate()
{
    AScrollingState::OnDeactivate();
}

const Toshi::TClass& AInteriorSpecialPathData::GetPathClass()
{
    return AInteriorSpecialPath::m_sClass;
}


const Toshi::TArray<Toshi::TGUIPropertySpec*>* AGUIRenderModel::GetPropertyInfoSet() const
{
    return ms_oPropertySet;
}

const Toshi::TSortedArray<Toshi::TGUIPropertySpec*, Toshi::TGUIPropertySpec::Comparator>* AGUIRenderModel::GetPropertyInfoOrderedSet() const
{
    return ms_oPropertySetOrdered;
}

const Toshi::TGUIWidgetInfo* __stdcall AFossilHuntWorldMap::GetStaticWidgetInfo()
{
    return ms_widget_info;
}

const Toshi::TArray<Toshi::TGUIPropertySpec*>* AFossilHuntWorldMap::GetPropertyInfoSet() const
{
    return ms_oPropertySet;
}

const Toshi::TSortedArray<Toshi::TGUIPropertySpec*, Toshi::TGUIPropertySpec::Comparator>* AFossilHuntWorldMap::GetPropertyInfoOrderedSet() const
{
    return ms_oPropertySetOrdered;
}

void AFossilHuntWorldMap::OnUpdate(float deltaTime)
{
    AFossilHuntRegionMap::OnUpdate(deltaTime);
}

Toshi::TObject* __stdcall AFossilHuntWorldMap::CreateObjectInPlace(void* memory)
{
    return new (memory) AFossilHuntWorldMap;
}

void AGeomTemplateInstance::UpdateGeom()
{
    UpdateBoneGeom();
}

bool APrimPlugin::IsPrimIntersectSupported(APrim const* prim) const
{
    if (prim->GetPrimType() != (APrim::PrimType)4)
    {
        return true;
    }
    return false;
}

void ASimpleAnimation::Play()
{
    PlayAnimation(m_oAnimation, (m_ucFlags & 2) != 0, false);
}

void ASimpleAnimation::Stop()
{
    StopAnimation(m_oAnimation);
}

float AUnitTimers::GetTimerLife(const int& index)
{
    if (index < 10)
        return m_aTimers[index].m_fTimerLife;
    return 0.0f;
}

float AUnitTimers::GetTimerStart(const int& index)
{
    if (index < 10)
        return m_aTimers[index].m_fTimerStart;
    return 0.0f;
}

bool AUnitTimers::IsTimerUp(const int& index)
{
    if (index < 10)
        return m_aTimers[index].IsTimerUp();
    return true;
}

AVisitorMemory::AVisitorMemory()
{
}

ADriveSystem::ADriveSystem()
    : m_iNumDriveGroups(0),
      m_apDriveGroups(0)
{
}

bool ADriveSystem::Subsume(float urge)
{
    if (urge > 0.0f)
        return true;
    return false;
}

APointerController::APointerController()
{
}

APointerController::~APointerController()
{
}

ADriveGroup::ADriveGroup()
{
    m_iNumDrives = 0;
    m_apDrives = 0;
}

AUnitTimers::AUnitTimers()
{
}

float ADefecateDrive::Need(const AActiveUnit& unit)
{
    return unit.GetVar(2);
}


