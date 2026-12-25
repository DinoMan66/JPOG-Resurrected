// AFossilHuntGroundMap (SimJP.exe): the map the player picks a fossil hunting ground on.
#ifndef AFOSSILHUNTGROUNDMAP_H
#define AFOSSILHUNTGROUNDMAP_H
#include "AFossilHuntRegionMap.h"
#include "TObject.h"
#include "TGUIWidgetAction.h"

class AFossilHuntGround;

using Toshi::TClass;
using Toshi::TObject;

class AFossilHuntGroundMap : public AFossilHuntRegionMap
{
    TOSHI_DECLARE_CLASS(AFossilHuntGroundMap)

public:
    AFossilHuntGroundMap();
    virtual AFossilHuntGroundMap* Clone() const;

public:
    // In-class inline: the original never calls it out of line.
    __declspec(dllexport) void SetHuntGround(AFossilHuntGround* huntGround)
    {
        m_pHuntGround = huntGround;
    }
    virtual int GetYOffset() const;
    virtual int GetXOffset() const;

private:
    /* 0xA0 */ AFossilHuntGround* m_pHuntGround;

public:
    static const Toshi::TGUIWidgetInfo* __stdcall GetStaticWidgetInfo();

protected:
    AFossilHuntGroundMap(const AFossilHuntGroundMap& other);
    virtual const Toshi::TArray<Toshi::TGUIPropertySpec*>* GetPropertyInfoSet() const;
    virtual const Toshi::TSortedArray<Toshi::TGUIPropertySpec*, Toshi::TGUIPropertySpec::Comparator>* GetPropertyInfoOrderedSet() const;

    static Toshi::TGUIWidgetInfo* ms_widget_info;
    static Toshi::TSortedArray<Toshi::TGUIPropertySpec*, Toshi::TGUIPropertySpec::Comparator>* ms_oPropertySetOrdered;
    static Toshi::TArray<Toshi::TGUIPropertySpec*>* ms_oPropertySet;

public:
    virtual bool Serialise(PProperties* properties);
    virtual bool Deserialise(const PProperties* properties);
    virtual ~AFossilHuntGroundMap();

private:
    /* 0xA4 */ int m_unkA4;
    /* 0xA8 */ int m_unkA8;
    /* 0xAC */ int m_unkAC;
    /* 0xB0 */ int m_unkB0;
    /* 0xB4 */ Toshi::TGUIWidgetAction* m_pAddTeamAction;        // names: caller (UpdateWidgetActions)
    /* 0xB8 */ Toshi::TGUIWidgetAction* m_pRemoveTeamAction;
public:
    virtual bool OnPaint(Toshi::TGUIDisplayContext *);

public:
    virtual void SetSelectedRegion(AFossilHuntRegion *);

protected:
    void UpdateWidgetActions();

public:
    bool OnRemoveTeam();

public:
    bool OnAddTeam();
};

#endif
