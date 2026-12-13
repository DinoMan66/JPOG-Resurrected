// ASoma (SimJP.exe): the body of a neuron.
#ifndef ASOMA_H
#define ASOMA_H
#include "TObject.h"

using Toshi::TClass;
using Toshi::TObject;

class ASoma : public Toshi::TObject
{
    TOSHI_DECLARE_CLASS(ASoma)

public:
    float GetError();
    float SetError(float error);
    float GetActivation();
    float SetActivation(float activation);

private:
    /* 0x04 */ float m_fActivation;
    /* 0x08 */ float m_fError;

public:
    void Create(float activation);
};

#endif
