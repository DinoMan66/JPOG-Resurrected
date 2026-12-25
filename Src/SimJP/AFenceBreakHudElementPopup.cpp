// AFenceBreakHudElement: the face and the text of the warning.
#include "APopupHudClasses.h"
#include "TSystem.h"

extern float g_8c52a0;        // how long the warning stays
bool AFenceBreakHudElement::Init()
{
    bool result = APopupHudElement::Init();
    static Toshi::TPCString s_sFace = Toshi::TSystem::GetCStringPool()->Get("facebuttonMuldoon");
    SetDefaultPopupFace(s_sFace);
    SetDefaultPopupLabel(0x209A);
    return result;
}

void AFenceBreakHudElement::Trigger()
{
    float duration = g_8c52a0;
    OnTrigger(duration);
}
