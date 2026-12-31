// AAxon (SimJP.exe): one connection of the neural network.
#ifndef AAXON_H
#define AAXON_H
#include "TObject.h"

class ASoma;

using Toshi::TClass;
using Toshi::TObject;

class AAxon : public Toshi::TObject
{
    TOSHI_DECLARE_CLASS(AAxon)

public:
    AAxon();
    float GetWeight();
    float SetWeight(float weight);
    ASoma* Target();
    float ComputeErrorInput();
    float ComputeActivationInput();
    void Create(ASoma* source, ASoma* target);
    void Init(float weight);

private:
    friend class ASoma;
    /* 0x04 */ float m_fWeight;
    /* 0x08 */ unsigned char m_unk08[0x4];
    /* 0x0C */ ASoma* m_pSource;
    /* 0x10 */ ASoma* m_pTarget;

public:
    ASoma* Source();

public:
    virtual ~AAxon();

public:
    float AdjustWeight(float rate, float momentum);
};

#endif
