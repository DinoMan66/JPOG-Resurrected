// ALoadSaveState: construction. In a file of its own: the derived states call it out of line.
#include "ALoadSaveState.h"
#include "AMessagePopup.h"
#include "PGUIDialog.h"
#include "PGUISliderBar.h"
#include "TNewDelete.h"
#include "TSystem.h"

ALoadSaveState::ALoadSaveState()
    : m_pDialog(0),
      m_pProgressDialog(0),
      m_pGameList(0),
      m_pSelectButton(0),
      m_pSizeLabel(0),
      m_pTimeLabel(0),
      m_unk60(0),
      m_unk64(0),
      m_pLabel68(0),
      m_pLabel6C(0),
      m_unk74(-1),
      m_unk78(-1),
      m_unk7C(-1),
      m_unk80(0.0f),
      m_unk84(0.0f),
      m_uiMode(1)
{
    m_pProgressDialog = new AMessagePopup("ASaveLoadPopup");
    if (!s_pProgress)
    {
        Toshi::TCStringPool* pool = Toshi::TSystem::GetCStringPool();
        s_pProgress = static_cast<PGUISliderBar*>(m_pProgressDialog->GetGUIDialog()->FindNamedChild(pool->Get("ProgressSlider")));
    }
    s_pProgress->SetState(4, false);
}

ALoadSaveState::ALoadSaveState(unsigned int mode)
    : m_pDialog(0),
      m_pProgressDialog(0),
      m_pGameList(0),
      m_pSelectButton(0),
      m_pSizeLabel(0),
      m_pTimeLabel(0),
      m_unk60(0),
      m_unk64(0),
      m_pLabel68(0),
      m_pLabel6C(0),
      m_unk74(-1),
      m_unk78(-1),
      m_unk7C(-1),
      m_unk80(0.0f),
      m_unk84(0.0f),
      m_uiMode(mode)
{
    m_pProgressDialog = new AMessagePopup("ASaveLoadPopup");
    if (!s_pProgress)
    {
        Toshi::TCStringPool* pool = Toshi::TSystem::GetCStringPool();
        s_pProgress = static_cast<PGUISliderBar*>(m_pProgressDialog->GetGUIDialog()->FindNamedChild(pool->Get("ProgressSlider")));
    }
    s_pProgress->SetState(4, false);
}
