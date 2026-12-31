// AVisibleUnit::LoadAnimationModels: the model of a unit with its animations.
#include "AActiveUnit.h"
#include "AAnimatableObject.h"
#include "AAnimatableObjectCreateData.h"
#include "AUnitFactoryUnitType.h"
#include "TCString.h"
#include "TNewDelete.h"
#include "TSystem.h"

extern "C" __declspec(dllimport) int __cdecl sprintf(char* buffer, const char* format, ...);

// Without a name the model is the one that the type of the unit names.
bool AVisibleUnit::LoadAnimationModels(const Toshi::TCString* name)
{
    Toshi::TCStringPool* pool = Toshi::TSystem::GetCStringPool();
    static Toshi::TPCString s_sUnitFlags = pool->Get("UnitFlags");
    static Toshi::TPCString s_sFlags = pool->Get("Flags");
    static Toshi::TPCString s_sAnimations = pool->Get("Animations");
    static Toshi::TPCString s_sCenterHeight = pool->Get("CenterHeight");
    static Toshi::TPCString s_sVisRadius = pool->Get("VisRadius");
    static Toshi::TPCString s_sTraits = pool->Get("Traits");
    static Toshi::TPCString s_sSkin = pool->Get("Skin");

    Toshi::TPCString modelName;
    AAnimatableObjectCreateData createData;
    AUnitFactoryUnitType* unitType = m_pTypeInfo;
    unsigned int flags;
    if (unitType->GetUnitAttribute(flags, s_sUnitFlags, s_sFlags) == true)
    {
        createData.SetCached((flags & 0x100000) ? true : false);
    }
    Toshi::TResource* sceneNode = GetSceneGraphNode(SHADOW_DEFAULT);
    if (m_pAnimatableObject == 0)
    {
        m_pAnimatableObject = new AAnimatableObject();
    }

    char fileName[256];
    if (name != 0)
    {
        sprintf(fileName, "%s%s", "Data/Models/", name->GetString(0));
    }
    else
    {
        unitType->GetUnitAttribute(modelName, s_sAnimations, pool->Get("Model"));
        sprintf(fileName, "%s%s", "Data/Models/", modelName->GetString(0));
    }
    createData.SetModelName(fileName);
    createData.SetWalkAnimSpeed(LoadBaseWalkSpeedScale());
    createData.SetRunAnimSpeed(LoadBaseRunSpeedScale());
    createData.SetUnitName(unitType->GetName());

    // How far away the model fades out depends on what the unit is
    AFadeDist::Type fadeType;
    if (m_uiUnitFlags & UNITFLAG_BUILDING)
    {
        fadeType = static_cast<AFadeDist::Type>(4);
    }
    else if (m_uiUnitFlags & UNITFLAG_ACTIVEUNIT)
    {
        fadeType = static_cast<AFadeDist::Type>(2);
    }
    else if (IsVisitor() || IsStaff())
    {
        fadeType = static_cast<AFadeDist::Type>(5);
    }
    else if (m_uiUnitFlags & UNITFLAG_VEHICLE)
    {
        fadeType = static_cast<AFadeDist::Type>(3);
    }
    else
    {
        fadeType = static_cast<AFadeDist::Type>(4);
    }
    createData.m_eFadeType = fadeType;
    m_pAnimatableObject->Create(createData, sceneNode);

    int material = 0;
    if (unitType->GetUnitAttribute(material, s_sAnimations, s_sSkin))
    {
        m_pAnimatableObject->SetSingleMaterial(material);
    }
    return true;
}
