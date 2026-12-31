// APositionArrow (SimJP.exe): the arrow that marks a position on the ground.
#ifndef APOSITIONARROW_H
#define APOSITIONARROW_H
#include "TObject.h"
#include "AGameController.h"
#include "TVector.h"

using Toshi::TClass;
using Toshi::TObject;

class APositionArrow : public Toshi::TObject
{
    TOSHI_DECLARE_CLASS(APositionArrow)

public:
    virtual ~APositionArrow();

public:
    APositionArrow();

public:
    // In-class inline: the original never calls it out of line.
    __declspec(dllexport) void SetWaveFreq(const float& frequency)
    {
        m_fWaveFreq = frequency;
    }
    void Render();
    void SetVisible(const bool& visible);
    void SetPosition(const Toshi::TVector3& position);
    void SetPosition(const Toshi::TVector2& position);
    // In-class inline: the original never calls it out of line.
    __declspec(dllexport) void SetWaveAmplitude(const float& amplitude)
    {
        m_fWaveAmplitude = amplitude;
    }
    // In-class inline: the original never calls it out of line.
    __declspec(dllexport) void SetTerrainHeightOffset(const float& offset)
    {
        m_fTerrainHeightOffset = offset;
    }
    const Toshi::TVector2& GetPosition();

private:
    /* 0x04 */ class AAnimatableObject* m_pAnimObject;
    /* 0x08 */ Toshi::TVector2 m_oPosition;
    /* 0x10 */ float m_fTerrainHeightOffset;
    /* 0x14 */ float m_unk14;
    /* 0x18 */ float m_unk18;
    /* 0x1C */ float m_fWaveFreq;
    /* 0x20 */ float m_fWaveAmplitude;

public:
    bool IsVisible();
    void SetSceneGraphGroup(const AGameController::SCENEGRAPHMODELGROUPS& group);
};

#endif
