// APhotoAnalyser (SimJP.exe): scores the photographs the player takes.
#ifndef APHOTOANALYSER_H
#define APHOTOANALYSER_H
#include "TObject.h"

class ADinoAnalyserComponent;
class APhotoAlbum;

using Toshi::TClass;
using Toshi::TObject;

class APhotoAnalyser : public Toshi::TObject
{
    TOSHI_DECLARE_CLASS(APhotoAnalyser)

public:
    const ADinoAnalyserComponent& GetDinoAnalyser() const;
    APhotoAlbum* GetParentAlbum();

private:
    const float& GetAnalyserRange();
    void SetScoreWeightsFromConstants();

private:
    /* 0x04 */ APhotoAlbum* m_pParentAlbum;
    /* 0x08 */ float m_fAnalyserRange;
    /* 0x0C */ float m_fWeight0C;
    /* 0x10 */ float m_fWeight10;
    /* 0x14 */ float m_fWeight14;
    /* 0x18 */ float m_fWeight18;
    /* 0x1C */ unsigned char m_unk1C[0x4];
    /* 0x20 */ ADinoAnalyserComponent* m_pDinoAnalyser;

private:
    void SetDefaultScoreWeights();
};

#endif
