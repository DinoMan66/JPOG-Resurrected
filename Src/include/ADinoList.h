// ADinoList (SimJP.exe): the list of dinosaur species and their populations.
#ifndef ADINOLIST_H
#define ADINOLIST_H
#include "TObject.h"
#include "TVector.h"
#include "ADinoInfo.h"

#include "ADNAItem.h"

extern int g_8c5548;

class ADinoInfo;

class AUnit;

class ADinoList : public Toshi::TObject
{
    TOSHI_DECLARE_CLASS(ADinoList)

public:
    virtual ~ADinoList();

public:
    ADinoList();

public:
    // inline exports (the original's copies sit in the inline export block)
    __declspec(dllexport) const ADinoInfo* GetDinoInfo(int index) const
    {
        return &m_aDinoInfo[index];
    }
    int FindDinosaur(const Toshi::TPCString& name);
    int FindDinosaur(const char* name);
    void HaveDestroyedDinosaur(AUnit* unit);
    void SetDNA(const Toshi::TPCString& name, int dna);
    bool AtMaximumDinoCapacity() const;
    class AUnit* SpawnNewDinosaur(int type, const Toshi::TVector3& position, const Toshi::TVector3& facing);
    class AUnit* SpawnNewDinosaur(int type);
    int GetDinoPopForClass(ADinoConstants::DinoClass dinoClass) const;
    // In-class inline: the original never calls it out of line.
    __declspec(dllexport) int GetDinoPop() const
    {
        return m_iDinoPop;
    }
    __declspec(dllexport) int GetNumDinoTypes() const
    {
        return m_iNumDinoTypes;
    }
    int GetNumIncompleteDinoTypes() const;
    int GetNumCanCreateDinoTypes() const;
    void AddInitialDNA();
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

public:
    bool Serialise(ASaveData &);
    bool Deserialise(ASaveData &);
    __declspec(dllexport) int GetNumExistingPopulationDinoTypes() const;
    int GetTotalDNALevelOfAllDinos() const;
    void SortDinoArray(Toshi::TArray<int>& types, int (__stdcall *compare)(const ADinoInfo*, const ADinoInfo*), int (__stdcall *compareEqual)(const ADinoInfo*, const ADinoInfo*));
    void RefreshDinoSpeciesCounts();
    int GetTotalDinoStarRatingInPark();
    void UnloadAllModels();

public:
    int GetDinoTypeForAcquisition(ADinoConstants::ItemType) const;

public:
    int GetRandomDinoType();

public:
    void HaveCreatedDinosaur(int);
    bool ExpandDinoMask(unsigned int mask, Toshi::TArray<int>& dinoTypes);
};

#endif
