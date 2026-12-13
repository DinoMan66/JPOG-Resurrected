// ADinoList (SimJP.exe): the list of dinosaur species and their populations.
#ifndef ADINOLIST_H
#define ADINOLIST_H
#include "TObject.h"
#include "ADinoInfo.h"

#include "ADNAItem.h"

extern int g_8c5548;

class ADinoInfo;

class ADinoList : public Toshi::TObject
{
    TOSHI_DECLARE_CLASS(ADinoList)

public:
    const ADinoInfo* GetDinoInfo(int index) const;
    int FindDinosaur(const Toshi::TPCString& name);
    void SetDNA(const Toshi::TPCString& name, int dna);
    bool AtMaximumDinoCapacity() const;
    int GetDinoPopForClass(ADinoConstants::DinoClass dinoClass) const;
    int GetDinoPop() const;
    int GetNumDinoTypes() const;
    void CheatGiveValidInitialDNA();
    void CheatGiveValidFullDNA();
    void CheatGiveAllFullDNA();
    void CheatGiveAllInitialDNA();
    void ProcessDNAItem(ADNAItem& item);
    static int DinoCompareNameReverse(const ADinoInfo* a, const ADinoInfo* b);

public:
    void CheatGiveValidDNA(int amount);
    void CheatGiveAllDNA(int amount);
    int GetMaxDinoPop() const;
    static int __stdcall DinoCompareName(const ADinoInfo* a, const ADinoInfo* b);

private:
    /* 0x004 */ ADinoInfo m_aDinoInfo[40];
    /* 0xA04 */ int m_iNumDinoTypes;
    /* 0xA08 */ int m_iDinoPop;
    /* 0xA0C */ int m_aiDinoPopForClass[4];

public:
    int GetDinoPopForGroup(ADinoConstants::DinoClassSizeGroup group) const;
    int GetDinoPopForGroup(ADinoConstants::DinoClassEatGroup group) const;

private:
    void LoadDinoList();

public:
    void Create();

public:
    static int __stdcall DinoCompareWorthReverse(ADinoInfo const*, ADinoInfo const*);

public:
    static int __stdcall DinoCompareWorth(ADinoInfo const*, ADinoInfo const*);
};

#endif
