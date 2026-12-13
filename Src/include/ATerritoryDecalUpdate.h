// ATerritoryDecalUpdate (SimJP.exe): the update of a territory marking.
#ifndef ATERRITORYDECALUPDATE_H
#define ATERRITORYDECALUPDATE_H

class AUnitTerritory;

class ATerritoryDecalUpdate
{
public:
    bool IsTerritory(const AUnitTerritory& territory);

private:
    /* 0x00 */ unsigned char m_unk00[0x20];
    /* 0x20 */ const AUnitTerritory* m_pTerritory;
};

#endif
