// AUnitAestheticBoostEffect (SimJP.exe): a temporary boost to the looks of a unit.
#ifndef AUNITAESTHETICBOOSTEFFECT_H
#define AUNITAESTHETICBOOSTEFFECT_H

class PProperties;

class AUnit;

class AUnitAestheticBoostEffect
{
public:
    void SetActive(bool active);
    // In-class inline: the original never calls it out of line.
    __declspec(dllexport) bool IsActive()
    {
        return (m_ucFlags & 1) != 0;
    }

    __declspec(dllexport) float GetMonthlyCost()
    {
        if (m_ucFlags & 1)
        {
            return m_fMonthlyCost;
        }
        return 0.0f;
    }

private:
    /* 0x00 */ float m_fAestheticBoost;         // name: string "AestheticBoost"
    /* 0x04 */ float m_fMonthlyCost;            // name: string "MonthlyCost"
    /* 0x08 */ unsigned char m_ucFlags;

private:
    AUnitAestheticBoostEffect(PProperties const *);

public:
    static AUnitAestheticBoostEffect* __stdcall LoadEffect(AUnit* unit);
};

#endif
