// APositionArrow (SimJP.exe): the arrow that marks a position on the ground.
#ifndef APOSITIONARROW_H
#define APOSITIONARROW_H
#include "TObject.h"
#include "TVector.h"

using Toshi::TClass;
using Toshi::TObject;

class APositionArrow : public Toshi::TObject
{
    TOSHI_DECLARE_CLASS(APositionArrow)

public:
    void SetWaveFreq(const float& frequency);
    void SetVisible(const bool& visible);
    void SetPosition(const Toshi::TVector3& position);
    void SetWaveAmplitude(const float& amplitude);
    void SetTerrainHeightOffset(const float& offset);
    const Toshi::TVector2& GetPosition();

private:
    /* 0x04 */ class AAnimatableObject* m_pAnimObject;
    /* 0x08 */ Toshi::TVector2 m_oPosition;
    /* 0x10 */ float m_fTerrainHeightOffset;
    /* 0x14 */ unsigned char m_unk14[0x8];
    /* 0x1C */ float m_fWaveFreq;
    /* 0x20 */ float m_fWaveAmplitude;
};

#endif
