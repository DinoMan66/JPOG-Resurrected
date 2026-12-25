// ADialogFieldManager: the functions that turn a value into what a dialog shows.
// The original calls the string assignments and destructors of this file out of line
#define TOSHI_STRING_ASSIGN_NOT_INLINED
#include "ADialogClasses.h"
#include "TSystem.h"

ADialogFieldManager::ADialogFieldManager() : m_oTransformFunctions(10)
{
    Toshi::TCStringPool* pool = Toshi::TSystem::GetCStringPool();
    AddParamTransformFunction(pool->Get("TranslateScale100"), TranslateScale100);
    AddParamTransformFunction(pool->Get("TranslateDurationDescription"), TranslateDurationDescription);
    AddParamTransformFunction(pool->Get("TranslateFrequencyDescription"), TranslateFrequencyDescription);
}

ADialogFieldManager::~ADialogFieldManager()
{
}

void ADialogFieldManager::AddParamTransformFunction(const Toshi::TPCString& name, ADialogField::ValueConverter function)
{
    if (m_oTransformFunctions.FindKey(name).m_index != -1)
    {
        return;
    }
    m_oTransformFunctions.Insert(name, function);
}

ADialogField::ValueConverter ADialogFieldManager::FindParamTransformFunction(const Toshi::TPCString& name)
{
    Toshi::TMap<Toshi::TPCString, ADialogField::ValueConverter, Toshi::TComparator<Toshi::TPCString> >::Iterator it = m_oTransformFunctions.FindKey(name);
    if (it.m_index != -1)
    {
        return it->m_oValue;
    }
    return 0;
}
