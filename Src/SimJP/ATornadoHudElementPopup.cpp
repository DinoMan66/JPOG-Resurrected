// ATornadoHudElement: the face and the text of the warning.
#include "APopupHudClasses.h"
#include "TSystem.h"

extern float g_8c52a8;        // how long the warning stays
bool ATornadoHudElement::Init()
{
    bool result = APopupHudElement::Init();
    static Toshi::TPCString s_sFace = Toshi::TSystem::GetCStringPool()->Get("facebuttonArnold");
    SetDefaultPopupFace(s_sFace);
    SetDefaultPopupLabel(0x209C);
    return result;
}

void ATornadoHudElement::Trigger()
{
    float duration = g_8c52a8;
    OnTrigger(duration);
}
