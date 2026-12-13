// AUnitSelection (SimJP.exe): the player's currently selected unit.
#ifndef AUNITSELECTION_H
#define AUNITSELECTION_H
#include "AUnit.h"
#define TGUICOLOUR_IMPLICIT_COPY
#include "TGUIColour.h"

class AUnitSelection : public Toshi::TObject
{
    TOSHI_DECLARE_CLASS(AUnitSelection)

public:
    enum UnitSelectionType { };

    class __declspec(dllexport) UnitSelectionEvent
    {
    public:
        UnitSelectionEvent(Toshi::TManagedPtr<AUnitProxy> unit, UnitSelectionType type, const Toshi::TGUIColour& colour);
        Toshi::TGUIColour GetColour();
        UnitSelectionType GetType();
        Toshi::TManagedPtr<AUnitProxy> GetUnit();

    private:
        /* 0x00 */ Toshi::TManagedPtr<AUnitProxy> m_oUnit;
        /* 0x04 */ UnitSelectionType m_eType;
        /* 0x08 */ Toshi::TGUIColour m_oColour;
    };

    AUnit* GetSelectedUnit();
    void GetSelectedUnit(Toshi::TManagedPtr<AUnitProxy>& unit);
    void SetSelectionType(UnitSelectionType type);
    bool IsCalloutEnabled() const;
    void EnableCallouts(bool enable);
    Toshi::TEmitter<AUnitSelection, UnitSelectionEvent>& GetUnitTargetEmitter();
    Toshi::TEmitter<AUnitSelection, UnitSelectionEvent>& GetUnitSelectionEmitter();
    void SetStateUpdatedNeeded();
    void SelectPrevUnit();
    void SelectNextUnit();
    void SelectPrevUnitSameType();
    void SelectNextUnitSameType();
    void SelectPrevUnitNearest();
    void SelectNextUnitNearest();
    static AUnit* GetPrevNearestUnit(AUnit* unit);
    static AUnit* GetNextNearestUnit(AUnit* unit);
    static AUnit* GetPrevUnitSameType(AUnit* unit);
    static AUnit* GetNextUnitSameType(AUnit* unit);
    static AUnit* GetPrevUnit(AUnit* unit);
    static AUnit* GetNextUnit(AUnit* unit);

protected:
    static AUnit* GetUnitGlobal(AUnit* unit, int direction);
    static AUnit* GetUnitSameType(AUnit* unit, int direction);
    static AUnit* GetUnitNearest(AUnit* unit, int direction);

private:
    typedef AUnit* (__stdcall *GetUnitFunction)(AUnit* unit, int direction);

    void f5272a0(GetUnitFunction getUnit, int direction);
    void f526950(AUnit* unit);
    void f5274e0();

    /* 0x04 */ unsigned char m_unk04[0x20];
    /* 0x24 */ Toshi::TManagedPtr<AUnitProxy> m_pSelectedUnit;
    /* 0x28 */ UnitSelectionType m_eSelectionType;
    /* 0x2C */ Toshi::TGUIColour m_oSelectionColour;
    /* 0x30 */ unsigned char m_unk30[0x10];
    /* 0x40 */ bool m_bCalloutsEnabled;
    /* 0x41 */ unsigned char m_unk41[0x327];
    /* 0x368 */ int m_unk368;
    /* 0x36C */ unsigned char m_unk36C[4];
    /* 0x370 */ Toshi::TEmitter<AUnitSelection, UnitSelectionEvent> m_oUnitSelectionEmitter;
    /* 0x37C */ Toshi::TEmitter<AUnitSelection, UnitSelectionEvent> m_oUnitTargetEmitter;
};

#endif
