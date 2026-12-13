// ASafariPoint (SimJP.exe): one node of the safari tour route.
#ifndef ASAFARIPOINT_H
#define ASAFARIPOINT_H
#include "TObject.h"
#include "TVector.h"

using Toshi::TClass;
using Toshi::TObject;

class ASafariPoint : public Toshi::TObject
{
    TOSHI_DECLARE_CLASS(ASafariPoint)

public:
    bool IsLinkedToGate();
    const Toshi::TVector2& GetPosition() const;
    bool VehicleShouldReduceSpeed();
    void BuildDecals();
    void Destroy();

private:
    void RemoveFlag(unsigned char flag);

private:
    /* 0x04 */ unsigned char m_unk04[0xC];
    /* 0x10 */ unsigned char m_ucFlags;
    /* 0x11 */ unsigned char m_unk11[3];
    /* 0x14 */ Toshi::TVector2 m_oPosition;

public:
    void SetValid(bool valid);
    void SetLinkedToGate(bool linked);
    void SetVehicleShouldReduceSpeed(bool reduce);

private:
    bool IsFlag(unsigned char flag);
};

#endif
