// APhotoAnalyserComponent (SimJP.exe): one part of the scoring of a photograph.
#ifndef APHOTOANALYSERCOMPONENT_H
#define APHOTOANALYSERCOMPONENT_H
#include "TObject.h"
#include "TVector.h"

class APhotoAnalyser;

using Toshi::TClass;
using Toshi::TObject;

class AParam;
class AParams;

class APhotoAnalyserComponent : public Toshi::TObject
{
    TOSHI_DECLARE_CLASS(APhotoAnalyserComponent)

public:
    const float& GetScoreMultiplier();
    void SetScoreMultiplier(float multiplier);
    virtual float DetermineScore(const Toshi::TVector2& position, const Toshi::TVector2& facing, const float& distance);
    virtual void SetAnalyserRange(float range);
    virtual void SetParam(const AParams& params, AParams& result);
    virtual void LoadAnalyserSettings();

protected:
    APhotoAnalyser* GetOwner();

private:
    /* 0x04 */ float m_fAnalyserRange;
    /* 0x08 */ APhotoAnalyser* m_pOwner;
    /* 0x0C */ float m_fScoreMultiplier;

public:
    APhotoAnalyserComponent();
    APhotoAnalyserComponent(float range, class APhotoAnalyser* analyser);
    virtual ~APhotoAnalyserComponent();

protected:
    virtual bool IsLocationInView(Toshi::TVector2 const &, Toshi::TVector2 const &, Toshi::TVector2 const &, float const &);

public:
    void Initialise();
};

#endif
