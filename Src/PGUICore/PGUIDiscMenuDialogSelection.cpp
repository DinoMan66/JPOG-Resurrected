// PGUIDiscMenuDialog: where the disc is and what is selected on it.
#define PGUICORE_EXPORTS
#include "PGUIDiscMenuDialog.h"
#include "PGUIItemData.h"
#include "PGUIMenuTree.h"
#include "TGUIAudioContext.h"
#include "TGUIInterface.h"
#include "TGUIScreen.h"
#include "TGUISoundFactory.h"
#include "TGUIStyle.h"
#include "TGUIWidgetInfo.h"
#include "TNewDelete.h"
#include "TSystem.h"

// Keeps the disc inside the margins of the screen; x and y are the middle of the disc. The next level starts at the
// middle of the selected button.
void PGUIDiscMenuDialog::UpdatePosition(int& x, int& y)
{
    int screenWidth = GetScreen()->GetWidth();
    int screenHeight = GetScreen()->GetHeight();
    int posX = x;
    int posY = y;
    int halfWidth = GetWidth() / 2;
    if (m_pMenuTree->m_iMarginLeft > posX - halfWidth) {
        posX = m_pMenuTree->m_iMarginLeft + halfWidth;
    }
    if (posX + halfWidth > screenWidth - m_pMenuTree->m_iMarginRight) {
        posX = screenWidth - m_pMenuTree->m_iMarginRight - halfWidth;
    }
    int halfHeight = GetHeight() / 2;
    if (posY + halfHeight > screenHeight - m_pMenuTree->m_iMarginBottom) {
        posY = screenHeight - m_pMenuTree->m_iMarginBottom - halfHeight;
    }
    if (m_pMenuTree->m_iMarginTop > posY - halfHeight) {
        posY = m_pMenuTree->m_iMarginTop + halfHeight;
    }
    switch (m_eDisplayLevel) {
    case 1:
        {
            SetPosition(posX - halfWidth, posY - halfHeight);
            int buttonX;
            int buttonY;
            m_pSelectedButton->TransformWidgetToDevice(0, 0, buttonX, buttonY);
            x = buttonX - m_pSelectedButton->GetWidth() / 2;
            y = buttonY - m_pSelectedButton->GetHeight() / 2;
        }
        break;
    case 2:
        SetPosition(posX - halfWidth, posY - halfHeight);
        break;
    }
}

void PGUIDiscMenuDialog::UpdateSelection()
{
    if (m_pSelectedButton != 0) {
        m_pSelectedButton->SetFocused(IsFocused());
        m_pSelectedButton->SetStyle(m_pSelectedItem->m_pStyle->GetSelectedItemStyle(m_eDisplayLevel));
        m_pSelectedButton->Layout(-1, -1);
        m_pSelectedButton->Pack();
    }
}
