// AFadeDist (SimJP.exe): the distances at which models fade out.
#ifndef AFADEDIST_H
#define AFADEDIST_H
#include "TObject.h"

using Toshi::TClass;
using Toshi::TObject;

namespace Toshi { class TGFXFileInstanceObject; }
class AAnimatableObject;

class __declspec(dllexport) AFadeDist : public Toshi::TObject
{
    TOSHI_DECLARE_CLASS(AFadeDist)

public:
    enum Type
    {
    };

    static float GetFadeFar(AFadeDist::Type type)
    {
        return sm_afFadeDistFar[type];
    }
    static float GetFadeNear(AFadeDist::Type type)
    {
        return sm_afFadeDistNear[type];
    }

private:
    static float sm_afFadeDistFar[10];
    static float sm_afFadeDistNear[10];

    static void SetFade(AFadeDist::Type type, float fadeNear, float fadeFar);

public:
    AFadeDist& operator=(AFadeDist const&);

public:
    static void __stdcall SetFadeData(Toshi::TGFXFileInstanceObject* instance, Type type);
    static void __stdcall SetFadeData(AAnimatableObject* object, Type type);
    static void __stdcall LoadFadeData(int detail);
};

#endif
