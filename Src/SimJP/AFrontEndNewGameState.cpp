// AFrontEndNewGameState: the front end screen for a new game.
#include "ASimJPTerrainPreview.h"
#include "AFrontEndNewGameState.h"
#include "TNewDelete.h"

TOSHI_DEFINE_CLASS_FUNCTIONS(AFrontEndNewGameState)

bool AFrontEndNewGameState::HasInitialized()
{
    return m_bInitialized;
}

void AFrontEndNewGameState::ShowTrees(bool show)
{
    m_pTerrainPreview->ShowTrees(show);
}

void AFrontEndNewGameState::GenTextureFromTerrain(bool show)
{
    m_pTerrainPreview->GenTextureFromTerrain(show);
}

void AFrontEndNewGameState::GenerateTrees()
{
    if (m_bInitialized == true)
    {
        m_pTerrainPreview->m_bRotateIsland = true;
        m_pTerrainPreview->GenerateTrees();
    }
}

void AFrontEndNewGameState::GenerateTerrain()
{
    if (m_bInitialized == true)
    {
        m_pTerrainPreview->m_bRotateIsland = true;
        m_pTerrainPreview->GenerateTerrain();
    }
}

void AFrontEndNewGameState::Render()
{
    m_pTerrainPreview->Render();
}

bool __stdcall AFrontEndNewGameState::OnFocusChange(AFrontEndNewGameState* self, Toshi::TGUIScreen* screen, Toshi::TGUIFocusChangeEvent* widget)
{
    self->m_bUnk64 = true;
    self->ShowTrees(true);
    return true;
}

void AFrontEndNewGameState::SetSiteB(bool siteB)
{
    m_bSiteB = siteB;
}
