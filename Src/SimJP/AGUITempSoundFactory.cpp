// AGUITempSoundFactory: the sound of every event of the user interface.
#include "AGUIRenderClasses.h"
#include "AGUISystem.h"
#include "TNewDelete.h"
#include "TSystem.h"

AGUITempSoundFactory::AGUITempSoundFactory() : m_oSounds(10)
{
    AGUISystem::GetGUISystem()->GetGUIInterface();
    Toshi::TCStringPool* pool = Toshi::TSystem::GetCStringPool();
    m_oSounds.Insert(PPropertyName(pool->Get("TGUIScreen"), pool->Get("navigate")), 1);
    m_oSounds.Insert(PPropertyName(pool->Get("TGUIScreen"), pool->Get("navigate_fail")), 11);
    m_oSounds.Insert(PPropertyName(pool->Get("PGUIButton"), pool->Get("down")), 0);
    m_oSounds.Insert(PPropertyName(pool->Get("PGUIButton"), pool->Get("up")), 4294967295);
    m_oSounds.Insert(PPropertyName(pool->Get("PGUISliderBar"), pool->Get("increment")), 0);
    m_oSounds.Insert(PPropertyName(pool->Get("PGUISliderBar"), pool->Get("decrement")), 0);
    m_oSounds.Insert(PPropertyName(pool->Get("PGUISliderBar"), pool->Get("increment_fail")), 11);
    m_oSounds.Insert(PPropertyName(pool->Get("PGUISliderBar"), pool->Get("decrement_fail")), 11);
    m_oSounds.Insert(PPropertyName(pool->Get("PGUISliderBar"), pool->Get("knobdown")), 0);
    m_oSounds.Insert(PPropertyName(pool->Get("PGUISliderBar"), pool->Get("knobup")), 4294967295);
    m_oSounds.Insert(PPropertyName(pool->Get("PGUIListBox"), pool->Get("increment")), 0);
    m_oSounds.Insert(PPropertyName(pool->Get("PGUIListBox"), pool->Get("decrement")), 0);
    m_oSounds.Insert(PPropertyName(pool->Get("PGUIListBox"), pool->Get("increment_fail")), 11);
    m_oSounds.Insert(PPropertyName(pool->Get("PGUIListBox"), pool->Get("decrement_fail")), 11);
    m_oSounds.Insert(PPropertyName(pool->Get("PGUIListBox"), pool->Get("select")), 3);
    m_oSounds.Insert(PPropertyName(pool->Get("PGUIListBox"), pool->Get("select_fail")), 11);
    m_oSounds.Insert(PPropertyName(pool->Get("PGUITableBox"), pool->Get("increment")), 0);
    m_oSounds.Insert(PPropertyName(pool->Get("PGUITableBox"), pool->Get("decrement")), 0);
    m_oSounds.Insert(PPropertyName(pool->Get("PGUITableBox"), pool->Get("increment_fail")), 11);
    m_oSounds.Insert(PPropertyName(pool->Get("PGUITableBox"), pool->Get("decrement_fail")), 11);
    m_oSounds.Insert(PPropertyName(pool->Get("PGUITableBox"), pool->Get("select")), 3);
    m_oSounds.Insert(PPropertyName(pool->Get("PGUITableBox"), pool->Get("select_fail")), 11);
    m_oSounds.Insert(PPropertyName(pool->Get("PGUIMenuTree"), pool->Get("navigate")), 1);
    m_oSounds.Insert(PPropertyName(pool->Get("PGUIMenuTree"), pool->Get("descend")), 6);
    m_oSounds.Insert(PPropertyName(pool->Get("PGUIMenuTree"), pool->Get("descend_fail")), 11);
    m_oSounds.Insert(PPropertyName(pool->Get("PGUIMenuTree"), pool->Get("ascend")), 2);
    m_oSounds.Insert(PPropertyName(pool->Get("PGUIMenuTree"), pool->Get("ascend_fail")), 11);
    m_oSounds.Insert(PPropertyName(pool->Get("PGUIMenuTree"), pool->Get("select")), 3);
    m_oSounds.Insert(PPropertyName(pool->Get("PGUIMenuTree"), pool->Get("select_fail")), 11);
    m_oSounds.Insert(PPropertyName(pool->Get("PGUIMenuTree"), pool->Get("exit")), 2);
}

AGUITempSoundFactory::~AGUITempSoundFactory()
{
}

short AGUITempSoundFactory::GetSoundID(const PPropertyName& name)
{
    Toshi::TMap<PPropertyName, int, Toshi::TComparator<PPropertyName> >::Iterator it = m_oSounds.FindKey(name);
    if (it.m_index != -1)
    {
        return static_cast<short>(it->m_oValue);
    }
    return -1;
}

short AGUITempSoundFactory::FindSoundID(const PPropertyName& name)
{
    Toshi::TMap<PPropertyName, int, Toshi::TComparator<PPropertyName> >::Iterator it = m_oSounds.FindPair(name);
    if (it.m_index != -1)
    {
        return static_cast<short>(it->m_oValue);
    }
    return -1;
}
