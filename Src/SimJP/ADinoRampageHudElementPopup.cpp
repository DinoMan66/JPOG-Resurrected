// ADinoRampageHudElement: the face and the text of the warning.
#include "APopupHudClasses.h"
#include "TSystem.h"

extern float g_8c52a4;        // how long the warning stays
bool ADinoRampageHudElement::Init()
{
    bool result = APopupHudElement::Init();
    static Toshi::TPCString s_sFace = Toshi::TSystem::GetCStringPool()->Get("facebuttonMuldoon");
    SetDefaultPopupFace(s_sFace);
    SetDefaultPopupLabel(0x209B);
    return result;
}

void ADinoRampageHudElement::Trigger()
{
    float duration = g_8c52a4;
    OnTrigger(duration);
}
