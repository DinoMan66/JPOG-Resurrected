// AUnitFactory::LoadUnitType: reads the description of a type of unit.
// the string functions are calls in this file (MATCHING_NOTES #21)
#define TOSHI_STRING_ASSIGN_NOT_INLINED
#define TOSHI_LSTRING_ASSIGN_NOT_INLINED
#define TOSHI_LSTRING_DTOR_NOT_INLINED
#include "AUnitManager.h"
#include "AApplication.h"
#include "AUnitFactoryUnitType.h"
#include "PProperties.h"
#include "PPropertyReader.h"
#include "TKernelInterface.h"
#include "TNewDelete.h"
#include "TSystem.h"

extern AApplication g_oTheApp;

// Loads Data/Units/<name>.ini, and <name>.inx on top of it when the type asks for that, and adds the type to the list.
// A class that is not in the game is looked up in Data/Units/<class>.dll.
AUnitFactoryUnitType* AUnitFactory::LoadUnitType(const Toshi::TPCString& name)
{
    Toshi::TCString fileName;
    PPropertyReader reader;
    Toshi::TPCString typeName(name);
    if (!name.GetCString().IsAllLowerCase())
    {
        Toshi::TCString lowerCase(name.GetCString());
        lowerCase.MakeLower();
        typeName = Toshi::TSystem::GetCStringPool()->Get(lowerCase);
    }
    fileName.Format("%s%s.ini", "Data/Units/", typeName.GetCString().GetString(0));
    if (!reader.Open(fileName))
    {
        return 0;
    }
    PProperties* properties = reader.LoadPropertyBlock();
    if (!properties)
    {
        reader.Close();
        return 0;
    }
    reader.Close();
    AUnitFactoryUnitType* type = new AUnitFactoryUnitType;
    type->m_oTypeName = typeName;
    type->m_pProperties = properties;

    Toshi::TCStringPool* pool = Toshi::TSystem::GetCStringPool();
    Toshi::TPCString section = pool->Get("Unit");
    Toshi::TPCString key = pool->Get("ScreenName");
    Toshi::TPCString screenName;
    if (!type->GetUnitAttribute(type->m_oScreenName, key, section) && type->GetUnitAttribute(screenName, key, section))
    {
        type->m_oScreenName = Toshi::TSystem::GetLocale()->GetTemporary(Toshi::TWString(screenName.GetCString().GetString(0)));
    }

    Toshi::TPCString className;
    key = pool->Get("TClass");
    Toshi::TClass* unitClass = 0;
    if (type->GetUnitAttribute(className, key, section))
    {
        unitClass = const_cast<Toshi::TClass*>(Toshi::TClass::Find(className.GetCString(), 0));
        if (!unitClass)
        {
            Toshi::TCString library;
            library += "Data/Units/";
            library += className.GetCString();
            library += ".dll";
            g_oTheApp.GetKernel()->LoadInterface(library);
            unitClass = const_cast<Toshi::TClass*>(Toshi::TClass::Find(className.GetCString(), 0));
        }
        if (unitClass && !unitClass->IsStaticInitialised())
        {
            unitClass->InitialiseStatic();
        }
    }
    type->m_pClass = unitClass;

    int useINX = 0;
    type->GetUnitAttribute(useINX, "UseINX", "Unit");
    if (useINX)
    {
        fileName.Format("%s%s.inx", "Data/Units/", typeName.GetCString().GetString(0));
        if (reader.Open(fileName) && reader.LoadPropertyBlock(*properties))
        {
            // The original looks at the next token here, but does nothing with it
            reader.GetLexer()->PeekNextToken(0);
        }
        reader.Close();
    }
    type->GetUnitAttribute(type->m_iNumUnitsAllowed, "UnitsAllowed", "UnitSpecific");
    LoadUnitSteerTraits(*type);
    LoadCollisionGeom(*type);
    m_oUnitList.InsertTail(type);
    return type;
}
