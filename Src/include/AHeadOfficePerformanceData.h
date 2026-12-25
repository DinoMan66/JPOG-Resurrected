// AHeadOfficePerformanceData (SimJP.exe): how head office rates the park.
#ifndef AHEADOFFICEPERFORMANCEDATA_H
#define AHEADOFFICEPERFORMANCEDATA_H
#include "TObject.h"
#include "TLString.h"

using Toshi::TClass;
using Toshi::TObject;

class ASaveData;
class AHeadOfficePerformanceData : public Toshi::TObject
{
    friend class AHeadOfficePerformanceDialog;
    friend class AParkInfo;
public:
    bool Serialise(ASaveData& data);
    bool Deserialise(ASaveData& data);

    TOSHI_DECLARE_CLASS(AHeadOfficePerformanceData)

public:
    enum FaceType
    {
    };

    bool IsCurrentlyMoneyGameOver();
    bool IsCurrentlyMoneyWarning();
    FaceType GetCurrentFaceType();
    int GetCurrentMessageId();
    void HaveHadHerbSlaughter();
    void HaveHadTornado(int deaths);

private:
    /* 0x04 */ int m_iMessageId;
    /* 0x08 */ FaceType m_eFaceType;
    /* 0x0C */ bool m_bMoneyWarning;
    /* 0x0D */ bool m_bMoneyGameOver;
    /* 0x0E */ bool m_bHadAllDNA;
    /* 0x0F */ bool m_bHadSecondDino;
    /* 0x10 */ bool m_bHadLowScore;
    /* 0x11 */ bool m_bHadOneDino;
    /* 0x12 */ bool m_bHadDigTeam;
    /* 0x13 */ bool m_bHadLowResearch;
    /* 0x14 */ bool m_bHadLowDNA;
    /* 0x15 */ bool m_bHadZeroStar;
    /* 0x16 */ bool m_bHadFewBuildings;
    /* 0x17 */ bool m_bHadNoNewDinosaurs;
    /* 0x18 */ bool m_unk18;
    /* 0x19 */ bool m_bHadTornado;
    /* 0x1A */ unsigned char m_unk1A[0x2];
    /* 0x1C */ int m_iTornadoDeaths;
    /* 0x20 */ bool m_bHadHerbSlaughter;

public:
    AHeadOfficePerformanceData();
    virtual ~AHeadOfficePerformanceData();
    void Clear();

public:
    Toshi::TLString GetCurrentMessage();

public:
    void RecalculateMessage();
};

#endif
