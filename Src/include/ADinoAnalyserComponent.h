// ADinoAnalyserComponent (SimJP.exe): the part of a building that rates dinosaurs.
#ifndef ADINOANALYSERCOMPONENT_H
#define ADINOANALYSERCOMPONENT_H
#include "TObject.h"
#include "TArray.h"

using Toshi::TClass;
using Toshi::TObject;

class ADinoAnalyserComponent : public Toshi::TObject
{
    TOSHI_DECLARE_CLASS(ADinoAnalyserComponent)

public:
    class DinoInfo
    {
    public:
        /* 0x00 */ unsigned char m_unk00[4];
    };

    const Toshi::TArray<DinoInfo>& GetDinoScoreArray() const;

private:
    bool IsDinoSleeping(class AUnitDinosaur* dinosaur);

    /* 0x04 */ unsigned char m_unk04[0x14];
    /* 0x18 */ Toshi::TArray<DinoInfo> m_oDinoScores;
};

#endif
