// PGUIDiscMenuDialog: a stick points at the item of the disc to select.
#define PGUICORE_EXPORTS
#include <math.h>
#include "PGUIDiscMenuDialog.h"
#include "PGUIDiscLayout.h"
#include "PGUIItemData.h"
#include "PGUIMenuTree.h"
#include "PPropertyName.h"
#include "TGUIAudioContext.h"
#include "TGUIInterface.h"
#include "TGUIScreen.h"
#include "TGUISoundFactory.h"
#include "TMath.h"
#include "TSystem.h"
#include "TVector.h"

bool PGUIDiscMenuDialog::OnAxisMove(Toshi::TInputInterface::InputEvent* event, int doodad)
{
    if (event->GetDoodad() == 0x10019 || event->GetDoodad() == 0x1001B || event->GetDoodad() == 0x20001) {
        PGUIDiscLayout* layout = static_cast<PGUIDiscLayout*>(m_pMenuPanel->GetLayoutManager());
        float x = event->GetMagnitudeFloat(0);
        float y = event->GetMagnitudeFloat(1);
        Toshi::TVector2 axis(x, y);
        float magnitude = axis.Magnitude();
        if (m_pSelectedItem != 0 && magnitude < 0.5f) {
            m_unkF4 = 0;
            return true;
        }
        if (m_pSelectedItem == 0 && magnitude < 0.75f) {
            return true;
        }

        // Which slot the stick points at: the angles run from 0 to 2 pi, and a slot reaches half a step to both sides
        float angle = atan2(event->GetMagnitudeFloat(1), event->GetMagnitudeFloat(0));
        if (angle < 0.0f) {
            angle += Toshi::TMath::TWO_PI;
        }
        float offset = layout->GetOffsetAngle();
        Toshi::TMath::NormaliseAngle(offset);
        if (offset < 0.0f) {
            offset += Toshi::TMath::TWO_PI;
        }
        float step;
        if (layout->GetSlotCount() > 0) {
            step = Toshi::TMath::TWO_PI / layout->GetSlotCount();
        } else {
            step = Toshi::TMath::TWO_PI / m_pMenuPanel->GetChildCount();
        }
        if (layout->GetFlowDirection() == 1) {
            step = -step;
        }
        float slotAngle = angle - offset + step * 0.5f;
        Toshi::TMath::NormaliseAngle(slotAngle);
        if (slotAngle < 0.0f) {
            slotAngle += Toshi::TMath::TWO_PI;
        }
        int index = (int)(slotAngle / step);
        if (index >= 0 && index < m_pMenuPanel->GetChildCount()) {
            PGUIMenuTreeItem* item = GetItemAtIndex(index);
            if ((m_pSelectedItem == 0 || m_pSelectedItem != item) && item->CanSelect()) {
                Toshi::TCStringPool* pool = Toshi::TSystem::GetCStringPool();
                GetScreen()->GetAudioContext()->PlaySound(
                    GetInterface()->GetSoundFactory()->GetSoundID(PPropertyName(pool->Get("PGUIMenuTree"), pool->Get("navigate"))));
                m_pMenuTree->SetSelectedItem(item);
            }
        }
        return true;
    }
    return Toshi::TGUIWidget::OnAxisMove(event, doodad);
}
