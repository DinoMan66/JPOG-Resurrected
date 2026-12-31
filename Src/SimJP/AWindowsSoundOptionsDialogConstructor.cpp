// AWindowsSoundOptionsDialog: the constructor.
// the TLString destructor and the constructor of the value factory are calls in this file
#define TOSHI_LSTRING_DTOR_NOT_INLINED
#define PGUIPROPERTYVALUEFACTORY_CTOR_NOT_INLINED
#include "ADialogClasses.h"
#include "AGUISystem.h"
#include "PGUIDialog.h"
#include "PGUIListBox.h"
#include "PPropertyValue.h"
#include "TGUIWidget.h"
#include "TNewDelete.h"
#include "TSystem.h"

AWindowsSoundOptionsDialog::AWindowsSoundOptionsDialog()
    : AGameDialog("AWindowsSoundOptionsDialog", static_cast<AGUISystem::DialogLocation>(4), static_cast<AGUIGameHUD::HUDComponents>(0x4008)),
      m_iAmbientSample(-1),
      m_iVoiceSample(-1),
      m_bRestartNotified(false)
{
    AGUISystem::GetGUISystem();
    Toshi::TCStringPool* pool = Toshi::TSystem::GetCStringPool();
    Toshi::TSystem::GetLocale();
    m_apSliders[0] = m_pDialog->FindNamedChild(pool->Get("MusicVolume"));
    m_apSliders[1] = m_pDialog->FindNamedChild(pool->Get("SFXVolume"));
    m_apSliders[2] = m_pDialog->FindNamedChild(pool->Get("VoiceVolume"));
    m_apSliders[3] = m_pDialog->FindNamedChild(pool->Get("AmbientVolume"));
    m_apSliderLabels[3] = m_pDialog->FindNamedChild(pool->Get("MusicVolumeLabel"));
    m_apSliderLabels[2] = m_pDialog->FindNamedChild(pool->Get("SFXVolumeLabel"));
    m_apSliderLabels[1] = m_pDialog->FindNamedChild(pool->Get("VoiceVolumeLabel"));
    m_apSliderLabels[0] = m_pDialog->FindNamedChild(pool->Get("AmbientVolumeLabel"));
    m_pHardwareList = static_cast<PGUIListBox*>(m_pDialog->FindNamedChild("HardwareList"));
    Toshi::TLocale* locale = Toshi::TSystem::GetLocale();
    m_pHardwareItem = new PGUIItemData(1, 5);
    m_pHardwareItem->GetParameterValues()[0].SetTLString(locale->Get(0x4C90));
    m_pHardwareList->AddItem(m_pHardwareItem);
    m_pSoftwareItem = new PGUIItemData(1, 5);
    m_pSoftwareItem->GetParameterValues()[0].SetTLString(locale->Get(0x4C91));
    m_pHardwareList->AddItem(m_pSoftwareItem);
    m_pHardwareList->RefreshItemList();
}
