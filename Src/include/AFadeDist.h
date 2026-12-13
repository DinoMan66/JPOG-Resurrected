// AFadeDist (SimJP.exe): the distances at which models fade out.
#ifndef AFADEDIST_H
#define AFADEDIST_H
#include "TObject.h"

using Toshi::TClass;
using Toshi::TObject;

class AFadeDist : public Toshi::TObject
{
    TOSHI_DECLARE_CLASS(AFadeDist)

public:
    enum Type
    {
    };

    static float ms_afFadeFar[10];
    static float ms_afFadeNear[10];

    static float GetFadeFar(AFadeDist::Type type);
    static float GetFadeNear(AFadeDist::Type type);

private:
    static void SetFade(AFadeDist::Type type, float fadeNear, float fadeFar);

public:
    AFadeDist& operator=(AFadeDist const&);
};

#endif
