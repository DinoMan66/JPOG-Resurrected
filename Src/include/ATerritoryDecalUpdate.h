// ATerritoryDecalUpdate (SimJP.exe): the update of a territory marking.
#ifndef ATERRITORYDECALUPDATE_H
#define ATERRITORYDECALUPDATE_H
#include "TNodeList.h"

class AUnitTerritory;

class __declspec(dllexport) ATerritoryDecalUpdate : public Toshi::TNodeList<ATerritoryDecalUpdate>::TNode
{
public:
    ATerritoryDecalUpdate();
    virtual ~ATerritoryDecalUpdate();
    void SetUpdateOn(AUnitTerritory& territory, float duration);

private:
    static const float m_cfBlendAmount;

    bool CreateDecals();
    void UpdateDecals();
    void RemoveDecals();

public:
    bool Update(float deltaTime);
    bool IsTerritory(const AUnitTerritory& territory);

private:
    /* 0x10 */ float m_fAlphaRate;                  // name: caller (SetUpdateOn)
    /* 0x14 */ float m_fAlpha;                      // name: caller (UpdateDecals)
    /* 0x18 */ float m_fDuration;                   // name: guess (the second argument of SetUpdateOn)
    /* 0x1C */ float m_unk1C;
    /* 0x20 */ AUnitTerritory* m_pTerritory;
};

#endif
