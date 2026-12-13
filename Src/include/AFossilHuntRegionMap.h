// AFossilHuntRegionMap (SimJP.exe): the map of fossil hunting regions.
#ifndef AFOSSILHUNTREGIONMAP_H
#define AFOSSILHUNTREGIONMAP_H
#include "AGUIWidgetDecls.h"
#include "TObject.h"

class AFossilHuntRegion;
class AFossilHuntDialog;
class PProperties;

using Toshi::TClass;
using Toshi::TObject;

class AFossilHuntRegionMap : public Toshi::TObject
{
    TOSHI_DECLARE_CLASS(AFossilHuntRegionMap)

public:
    virtual int GetYOffset() const;
    virtual int GetXOffset() const;
    AFossilHuntRegion* GetSelectedRegion() const;
    void SetOwnerDialog(AFossilHuntDialog* dialog);
    virtual bool AcceptsFocus() const;
    void SetFixedSelectedRegion(bool fixedRegion);
    virtual void Pack();

private:
    /* 0x04 */ unsigned char m_unk04[0x80];
    /* 0x84 */ bool m_bPacked;
    /* 0x85 */ unsigned char m_unk85[0xF];
    /* 0x94 */ AFossilHuntRegion* m_pSelectedRegion;
    /* 0x98 */ bool m_bFixedSelectedRegion;
    /* 0x99 */ unsigned char m_unk99[0x3];
    /* 0x9C */ AFossilHuntDialog* m_pOwnerDialog;

public:
    static const Toshi::TGUIWidgetInfo* __stdcall GetStaticWidgetInfo();

protected:
    virtual const Toshi::TArray<Toshi::TGUIPropertySpec*>* GetPropertyInfoSet() const;
    virtual const Toshi::TSortedArray<Toshi::TGUIPropertySpec*, Toshi::TGUIPropertySpec::Comparator>* GetPropertyInfoOrderedSet() const;

    static Toshi::TGUIWidgetInfo* ms_widget_info;
    static Toshi::TSortedArray<Toshi::TGUIPropertySpec*, Toshi::TGUIPropertySpec::Comparator>* ms_oPropertySetOrdered;
    static Toshi::TArray<Toshi::TGUIPropertySpec*>* ms_oPropertySet;

public:
    virtual void OnUpdate(float deltaTime);

public:
    virtual bool Serialise(PProperties* properties);
    virtual bool Deserialise(const PProperties* properties);
    virtual ~AFossilHuntRegionMap();
};

#endif
