// AUnitAestheticBoostEffect (SimJP.exe): a temporary boost to the looks of a unit.
#ifndef AUNITAESTHETICBOOSTEFFECT_H
#define AUNITAESTHETICBOOSTEFFECT_H

class AUnitAestheticBoostEffect
{
public:
    void SetActive(bool active);
    bool IsActive();

private:
    /* 0x00 */ unsigned char m_unk00[0x8];
    /* 0x08 */ unsigned char m_ucFlags;
};

#endif
