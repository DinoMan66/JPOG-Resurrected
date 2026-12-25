// AFadeDist: the distances at which models fade out.
#include "AFadeDist.h"
#include "TGFXFileInstanceObject.h"
#include "TNewDelete.h"

TOSHI_DEFINE_CLASS_FUNCTIONS(AFadeDist)

float AFadeDist::sm_afFadeDistFar[10];
float AFadeDist::sm_afFadeDistNear[10];

void AFadeDist::SetFade(AFadeDist::Type type, float fadeNear, float fadeFar)
{
    sm_afFadeDistNear[type] = fadeNear;
    sm_afFadeDistFar[type] = fadeFar;
}

AFadeDist& AFadeDist::operator=(AFadeDist const&)
{
    return *this;
}

void AFadeDist::SetFadeData(Toshi::TGFXFileInstanceObject* instance, AFadeDist::Type type)
{
    instance->SetFadeDistances(sm_afFadeDistNear[type], sm_afFadeDistFar[type]);
}
