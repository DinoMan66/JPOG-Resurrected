// ADinoAnalyserComponent (SimJP.exe): the part of a building that rates dinosaurs.
#ifndef ADINOANALYSERCOMPONENT_H
#define ADINOANALYSERCOMPONENT_H
#include "AGeom.h"
#include "TObject.h"
#include "TArray.h"
#include "TLString.h"
#include "APhotoAnalyserComponent.h"

using Toshi::TClass;
using Toshi::TObject;

class ADinoAnalyserComponent : public APhotoAnalyserComponent
{
    TOSHI_DECLARE_CLASS(ADinoAnalyserComponent)

public:
    ADinoAnalyserComponent();
    ADinoAnalyserComponent(float range, APhotoAnalyser* analyser);
    virtual ~ADinoAnalyserComponent();

public:
    class DinoInfo
    {
    public:
        DinoInfo(const Toshi::TLString& name, int score)
        {
            m_strName = name;
            m_iCount = 1;
            m_iScore = score;
        }
        DinoInfo() {}

        /* 0x00 */ Toshi::TLString m_strName;         // name: caller (AddDinoScoreInfo)
        /* 0x04 */ int m_iScore;                      // name: caller (AddDinoScoreInfo)
        /* 0x08 */ int m_iCount;                      // name: caller (AddDinoScoreInfo)
    };

    const Toshi::TArray<DinoInfo>& GetDinoScoreArray() const;

private:
    // Finds out if a part of the dinosaur is on the right side of all six planes of the view. The class is not
    // exported; name: guess (IsDinosaurVisible)
    class AVisibleGeomVisitor : public AGeom::ConstVisitor
    {
    public:
        AVisibleGeomVisitor(Toshi::TPlane* planes) : m_pPlanes(planes), m_bVisible(false) {}
        virtual void Visit(const AGeom* geom, const ATransform& transform);

        /* 0x04 */ Toshi::TPlane* m_pPlanes;
        /* 0x08 */ bool m_bVisible;
    };

    bool IsDinosaurVisible(class AUnitDinosaur* dinosaur, Toshi::TPlane* planes);

private:
    bool IsDinoSleeping(class AUnitDinosaur* dinosaur);

    /* 0x10 */ int m_unk10;
    /* 0x14 */ float m_unk14;
    /* 0x18 */ Toshi::TArray<DinoInfo> m_oDinoScores;

private:
    bool IsDinoDrinking(AUnitDinosaur *);
    bool IsDinoEating(AUnitDinosaur *);
    bool IsDinoViolent(AUnitDinosaur *);
    bool IsDinoPlaying(AUnitDinosaur *);
    bool IsDinoHunting(AUnitDinosaur *);
    void AddDinoScoreInfo(Toshi::TLString &, int);
};

#endif
