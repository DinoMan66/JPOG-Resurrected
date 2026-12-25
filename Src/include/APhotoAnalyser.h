// APhotoAnalyser (SimJP.exe): scores the photographs the player takes.
#ifndef APHOTOANALYSER_H
#define APHOTOANALYSER_H
#include "TObject.h"
#include "TVector.h"

class ADinoAnalyserComponent;
class APhotoAnalyserComponent;
class ATerrainAnalyserComponent;
class ATreeAnalyserComponent;
class AWildLifeAnalyserComponent;
class APhotoAlbum;
class AParams;

using Toshi::TClass;
using Toshi::TObject;

class APhotoAnalyser : public Toshi::TObject
{
    TOSHI_DECLARE_CLASS(APhotoAnalyser)

public:
    APhotoAnalyser();
    const ADinoAnalyserComponent& GetDinoAnalyser() const;
    APhotoAlbum* GetParentAlbum();
    virtual ~APhotoAnalyser();
    virtual void SetParam(const AParams& params, AParams& result);

private:
    const float& GetAnalyserRange();
    void SetScoreWeightsFromConstants();

private:
    enum
    {
        COMPONENT_TERRAIN,
        COMPONENT_DINOSAUR,
        COMPONENT_TREE,
        COMPONENT_WILDLIFE,
        NUM_COMPONENTS
    };

    /* 0x04 */ APhotoAlbum* m_pParentAlbum;
    /* 0x08 */ float m_fAnalyserRange;
    /* 0x0C */ float m_fWeight0C;
    /* 0x10 */ float m_fWeight10;
    /* 0x14 */ float m_fWeight14;
    /* 0x18 */ float m_fWeight18;
    /* 0x1C */ APhotoAnalyserComponent* m_apComponents[NUM_COMPONENTS];     // names: caller (Initiliase creates the components)

private:
    void SetDefaultScoreWeights();

public:
    float DeterminePhotoScore(Toshi::TVector2 const &, Toshi::TVector2 const &, float const &);

public:
    float GetAccumlatedWeights();

public:
    bool Initiliase(float range, APhotoAlbum* album);

public:
    void ReloadAllSettings();
};

#endif
