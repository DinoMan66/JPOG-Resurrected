// AFossilHuntGroundMap (SimJP.exe): the map the player picks a fossil hunting ground on.
#ifndef AFOSSILHUNTGROUNDMAP_H
#define AFOSSILHUNTGROUNDMAP_H
#include "AFossilHuntRegionMap.h"
#include "AGUIWidgetDecls.h"
#include "TObject.h"

class AFossilHuntGround;

using Toshi::TClass;
using Toshi::TObject;

class AFossilHuntGroundMap : public AFossilHuntRegionMap
{
    TOSHI_DECLARE_CLASS(AFossilHuntGroundMap)

public:
    void SetHuntGround(AFossilHuntGround* huntGround);
    virtual int GetYOffset() const;
    virtual int GetXOffset() const;

private:
    /* 0xA0 */ AFossilHuntGround* m_pHuntGround;

public:
    static const Toshi::TGUIWidgetInfo* __stdcall GetStaticWidgetInfo();

protected:
    virtual const Toshi::TArray<Toshi::TGUIPropertySpec*>* GetPropertyInfoSet() const;
    virtual const Toshi::TSortedArray<Toshi::TGUIPropertySpec*, Toshi::TGUIPropertySpec::Comparator>* GetPropertyInfoOrderedSet() const;

    static Toshi::TGUIWidgetInfo* ms_widget_info;
    static Toshi::TSortedArray<Toshi::TGUIPropertySpec*, Toshi::TGUIPropertySpec::Comparator>* ms_oPropertySetOrdered;
    static Toshi::TArray<Toshi::TGUIPropertySpec*>* ms_oPropertySet;

public:
    virtual bool Serialise(PProperties* properties);
    virtual bool Deserialise(const PProperties* properties);
    virtual ~AFossilHuntGroundMap();
};

#endif
