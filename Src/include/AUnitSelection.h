// AUnitSelection (SimJP.exe): the player's currently selected unit.
#ifndef AUNITSELECTION_H
#define AUNITSELECTION_H
#include "AUnit.h"
#include "TArray.h"
#include "TGUIScreen.h"
#include "TListenerList.h"
#include "TTask.h"
#define TGUICOLOUR_IMPLICIT_COPY
#include "TGUIColour.h"

class AUnit;
namespace Toshi { class TGUIFont; class TGUIScreenPaintEvent; }

class AUnitSelection : public Toshi::TTask
{
private:
    static bool m_bStateUpdateNeeded;
public:
    enum UnitSelectionColour { };
    void SetSelectionColour(UnitSelectionColour colour);
    void SetSelectionColour(float red, float green, float blue, float alpha);
    void SetSelectedUnit(const AUnit* unit);
private:
    TOSHI_DECLARE_CLASS(AUnitSelection)
    friend class AGameState;

public:
    AUnitSelection();
    virtual ~AUnitSelection();

public:
    virtual void OnActivate();
    virtual void OnDeactivate();

public:

public:
    enum UnitSelectionType { };

    class __declspec(dllexport) UnitSelectionEvent
    {
        friend class AToolbarHudElement;

    public:
        // In-class inline: UpdateSelectionListeners has it inline.
        UnitSelectionEvent(Toshi::TManagedPtr<AUnitProxy> unit, UnitSelectionType type, const Toshi::TGUIColour& colour)
            : m_oUnit(unit), m_eType(type), m_oColour(colour)
        {
        }
        // In-class inline: the original never calls it out of line.
        Toshi::TGUIColour GetColour()
        {
            return m_oColour;
        }
        // In-class inline: the original never calls it out of line.
        UnitSelectionType GetType()
        {
            return m_eType;
        }
        // In-class inline: the original never calls it out of line.
        Toshi::TManagedPtr<AUnitProxy> GetUnit()
        {
            return m_oUnit;
        }

    private:
        /* 0x00 */ Toshi::TManagedPtr<AUnitProxy> m_oUnit;
        /* 0x04 */ UnitSelectionType m_eType;
        /* 0x08 */ Toshi::TGUIColour m_oColour;
    };

    AUnit* GetSelectedUnit();
    void GetSelectedUnit(Toshi::TManagedPtr<AUnitProxy>& unit);
    void SetSelectionType(UnitSelectionType type);
    __declspec(dllexport) bool IsCalloutEnabled() const
    {
        return m_bCalloutsEnabled;
    }
    void EnableCallouts(bool enable);
    __declspec(dllexport) Toshi::TEmitter<AUnitSelection, UnitSelectionEvent>& GetUnitTargetEmitter()
    {
        return m_oUnitTargetEmitter;
    }
    __declspec(dllexport) Toshi::TEmitter<AUnitSelection, UnitSelectionEvent>& GetUnitSelectionEmitter()
    {
        return m_oUnitSelectionEmitter;
    }
    __declspec(dllexport) void SetStateUpdatedNeeded()
    {
        m_bStateUpdateNeeded = true;
    }
    __declspec(dllexport) void SelectPrevUnit()
    {
        SelectUnit(GetUnitGlobal, -1);
    }
    __declspec(dllexport) void SelectNextUnit()
    {
        SelectUnit(GetUnitGlobal, 1);
    }
    __declspec(dllexport) void SelectPrevUnitSameType()
    {
        SelectUnit(GetUnitSameType, -1);
    }
    __declspec(dllexport) void SelectNextUnitSameType()
    {
        SelectUnit(GetUnitSameType, 1);
    }
    __declspec(dllexport) void SelectPrevUnitNearest()
    {
        SelectUnit(GetUnitNearest, -1);
    }
    __declspec(dllexport) void SelectNextUnitNearest()
    {
        SelectUnit(GetUnitNearest, 1);
    }
    __declspec(dllexport) static AUnit* GetPrevNearestUnit(AUnit* unit)
    {
        return GetUnitNearest(unit, -1);
    }
    __declspec(dllexport) static AUnit* GetNextNearestUnit(AUnit* unit)
    {
        return GetUnitNearest(unit, 1);
    }
    __declspec(dllexport) static AUnit* GetPrevUnitSameType(AUnit* unit)
    {
        return GetUnitSameType(unit, -1);
    }
    __declspec(dllexport) static AUnit* GetNextUnitSameType(AUnit* unit)
    {
        return GetUnitSameType(unit, 1);
    }
    __declspec(dllexport) static AUnit* GetPrevUnit(AUnit* unit)
    {
        return GetUnitGlobal(unit, 1);
    }
    __declspec(dllexport) static AUnit* GetNextUnit(AUnit* unit)
    {
        return GetUnitGlobal(unit, 1);
    }

protected:
    static AUnit* GetUnitGlobal(AUnit* unit, int direction);
    static AUnit* GetUnitSameType(AUnit* unit, int direction);
    static AUnit* GetUnitNearest(AUnit* unit, int direction);

private:
    typedef AUnit* (__stdcall *GetUnitFunction)(AUnit* unit, int direction);

protected:
    void SelectUnit(GetUnitFunction getUnit, int direction);
private:

    // A line of text beside a unit
    class ACallout
    {
    public:
        /* 0x00 */ int m_unk00;
        /* 0x04 */ int m_iX;
        /* 0x08 */ int m_iY;
        /* 0x0C */ Toshi::TWString m_oText;
        /* 0x14 */ Toshi::TGUIColour m_oColour;
    };

    /* 0x24 */ Toshi::TManagedPtr<AUnitProxy> m_pSelectedUnit;
    /* 0x28 */ UnitSelectionType m_eSelectionType;
    /* 0x2C */ Toshi::TGUIColour m_oSelectionColour;
    /* 0x30 */ Toshi::TManagedPtr<AUnitProxy> m_pTargetedUnit;
    /* 0x34 */ UnitSelectionType m_eTargetType;
    /* 0x38 */ Toshi::TGUIColour m_oTargetColour;
    /* 0x3C */ float m_fTime;                   // name: guess (OnUpdate adds the frame time)
    /* 0x40 */ bool m_bCalloutsEnabled;
    /* 0x41 */ unsigned char m_unk41[3];
    /* 0x44 */ Toshi::TListener<AUnitSelection, Toshi::TGUIScreen, Toshi::TGUIScreenPaintEvent> m_oPaintListener;
    /* 0x58 */ ACallout m_aCallouts[32];
    /* 0x358 */ Toshi::TArray<ACallout*> m_apActiveCallouts;    // name: caller (RenderCallouts)
    /* 0x368 */ int m_iNumActiveCallouts;
    /* 0x36C */ Toshi::TGUIFont* m_pCalloutFont;                // name: caller (OnCreate)
    /* 0x370 */ Toshi::TEmitter<AUnitSelection, UnitSelectionEvent> m_oUnitSelectionEmitter;
    /* 0x37C */ Toshi::TEmitter<AUnitSelection, UnitSelectionEvent> m_oUnitTargetEmitter;
public:
    virtual bool OnCreate();

public:
    virtual bool OnUpdate(float);

public:
    void SetTargetColour(float, float, float, float);
    void SetTargetColour(UnitSelectionColour);
private:
    static float m_afSelectionColour[][4];

public:
    __declspec(dllexport) static Toshi::TGUIColour __stdcall GetSelectionColour(UnitSelectionColour colour)
    {
        return Toshi::TGUIColour(m_afSelectionColour[colour][0], m_afSelectionColour[colour][1], m_afSelectionColour[colour][2], m_afSelectionColour[colour][3]);
    }
    void GenerateCallouts();

protected:
    void UpdateSelectionListeners();
    void UpdateTargetListeners();

public:
    void SetTargetedUnit(AUnit const *);

public:
    void SetSelection(AUnit const *, UnitSelectionType);
    void SetTarget(AUnit const *, UnitSelectionType);
    static bool __stdcall RenderCallouts(AUnitSelection *, Toshi::TGUIScreen *, Toshi::TGUIScreenPaintEvent *);
};

#endif
