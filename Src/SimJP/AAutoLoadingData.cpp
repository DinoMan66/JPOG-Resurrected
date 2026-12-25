// AAutoLoadingData: settings that are filled in from the property files.
#include "AAutoLoadingData.h"
#include "AUnitStaticData.h"
#include "AUnitComponent.h"
#include "TNewDelete.h"
#include "AParamNamedTypeArray.h"

TOSHI_DEFINE_CLASS_FUNCTIONS(AAutoLoadingData)

AAutoLoadingData::AAutoLoadingData()
    : m_bUnk04(false)
{
}

AAutoLoadingData::LoadType AAutoLoadingData::GetLoadType() const
{
    return static_cast<LoadType>(0);
}

const AParam& AAutoLoadingData::GetParam(int index) const
{
    return m_oParams.GetParam(index);
}

const AParamNamedTypeArray* AAutoLoadingData::GetVariableTypeArray() const
{
    return 0;
}

AParamNamedTypeArray* AAutoLoadingData::GetVariableTypeArray()
{
    return 0;
}

void AAutoLoadingData::Imp_Initialise(const AUnit& unit)
{
}

void AAutoLoadingData::SetParam(int index, const AParam& param)
{
    m_oParams.SetParam(index, param);
}

AParam& AAutoLoadingData::SetParam(int index)
{
    return m_oParams.Param(index);
}

void AAutoLoadingData::SetVariable(int index, float value)
{
    m_oParams.SetParam(index, AParam(value));
}

void AAutoLoadingData::SetVariable(int index, int value)
{
    m_oParams.SetParam(index, AParam(value));
}

AParamNamedType* AAutoLoadingData::FindVariableType(const Toshi::TPCString& name) const
{
    const AParamNamedTypeArray* types = GetVariableTypeArray();
    if (types == 0)
    {
        return 0;
    }
    return const_cast<AParamNamedTypeArray*>(types)->FindType(name);
}

// not exported: runs the InitialiseStatic function of one class (called through TClass::RecurseTree). name: guess
static bool __stdcall InitialiseClass(Toshi::TClass* theClass, void* data)
{
    theClass->InitialiseStatic();
    return true;
}

void AAutoLoadingData::InitialiseAllToshiStatics()
{
    AUnitComponent::m_sClass.RecurseTree(0, 0, InitialiseClass, 0);
    AUnitStaticData::m_sClass.RecurseTree(0, 0, InitialiseClass, 0);
}
