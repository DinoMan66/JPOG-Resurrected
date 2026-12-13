// AFadeDist: the distances at which models fade out.
#include "AFadeDist.h"
#include "TNewDelete.h"

TOSHI_DEFINE_CLASS_FUNCTIONS(AFadeDist)

float AFadeDist::GetFadeFar(AFadeDist::Type type)
{
    return ms_afFadeFar[type];
}

float AFadeDist::GetFadeNear(AFadeDist::Type type)
{
    return ms_afFadeNear[type];
}

float AFadeDist::ms_afFadeFar[10];
float AFadeDist::ms_afFadeNear[10];

void AFadeDist::SetFade(AFadeDist::Type type, float fadeNear, float fadeFar)
{
    ms_afFadeNear[type] = fadeNear;
    ms_afFadeFar[type] = fadeFar;
}

AFadeDist& AFadeDist::operator=(AFadeDist const&)
{
    return *this;
}
