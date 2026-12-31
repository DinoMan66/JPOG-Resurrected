// ADrive (SimJP.exe): one of a dinosaur's drives.
#ifndef ADRIVE_H
#define ADRIVE_H
#include "TObject.h"

using Toshi::TClass;
using Toshi::TObject;

class ASaveData;
class AActiveUnit;

struct ADriveValue
{
    /* 0x00 */ unsigned int m_uiIDX;
    /* 0x04 */ float m_fValue;
};

class ADrive : public Toshi::TObject
{
    friend class AHumanBioDriveGroup;
    TOSHI_DECLARE_CLASS(ADrive)

public:
    ADrive();
    virtual ~ADrive();
    virtual bool Create(unsigned int index, const AActiveUnit& unit);
    virtual void Update(const AActiveUnit& unit);
    virtual bool Serialise(ASaveData& data);
    virtual bool Deserialise(ASaveData& data);
protected:
    virtual float Need(const AActiveUnit& unit) = 0;
    virtual float Avail(const AActiveUnit& unit) = 0;
public:
    __declspec(dllexport) void SetLastDriveValue(float value) { m_fLastDriveValue = value; }
    float GetA();
    float GetN();
    unsigned int GetDriveTypeA();
    __declspec(dllexport) float GetLastDriveValue() { return m_fLastDriveValue; }
    __declspec(dllexport) ADriveValue GetDriveValue() { return m_oDriveValue; }
    __declspec(dllexport) unsigned int GetDriveType() { return m_uiDriveType; }

    friend class ASelfPreservationDriveGroup;

protected:
    /* 0x04 */ ADriveValue m_oDriveValue;
    /* 0x0C */ float m_fLastDriveValue;
    /* 0x10 */ unsigned int m_uiDriveType;
    /* 0x14 */ float m_fN;
    /* 0x18 */ float m_fA;
};

#endif
