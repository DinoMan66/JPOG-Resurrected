// AFossilHuntRegionMap (SimJP.exe): the map of fossil hunting regions.
#ifndef AFOSSILHUNTREGIONMAP_H
#define AFOSSILHUNTREGIONMAP_H
#include "TGUIWidget.h"

namespace Toshi { class TVector2; class TGUITextureSection; }

class PGUIPanel;
class AFossilHuntRegion;
class AFossilHuntDialog;
class PProperties;

using Toshi::TClass;
using Toshi::TObject;

class AFossilHuntRegionMap : public Toshi::TGUIWidget
{
    TOSHI_DECLARE_CLASS(AFossilHuntRegionMap)

public:
    AFossilHuntRegionMap();
    virtual void SetSelectedRegion(AFossilHuntRegion* region);     // slot 42 (first added by this class)
    virtual void OnUpdate(float deltaTime);                        // slot 43
    virtual int GetXOffset() const;                                // slot 44
    virtual int GetYOffset() const;                                // slot 45
    virtual AFossilHuntRegionMap* Clone() const;

public:
    // In-class inline: the original never calls it out of line.
    __declspec(dllexport) AFossilHuntRegion* GetSelectedRegion() const
    {
        return m_pSelectedRegion;
    }
    // In-class inline: the original never calls it out of line.
    __declspec(dllexport) void SetOwnerDialog(AFossilHuntDialog* dialog)
    {
        m_pOwnerDialog = dialog;
    }
    virtual bool AcceptsFocus() const;
    void SetFixedSelectedRegion(bool fixedRegion);
    void SetRegionList(Toshi::TNodeList<AFossilHuntRegion>& regions);
    virtual void Pack();

protected:
    /* 0x8C */ PGUIPanel* m_pReticle;              // name: string ("tFossilHuntRecticle" is its style)

protected:
    /* 0x90 */ Toshi::TNodeList<AFossilHuntRegion>* m_pRegions;       // name: caller (SetRegionList)
    /* 0x94 */ AFossilHuntRegion* m_pSelectedRegion;
    /* 0x98 */ bool m_bFixedSelectedRegion;
    /* 0x99 */ unsigned char m_unk99[0x3];
    /* 0x9C */ AFossilHuntDialog* m_pOwnerDialog;

public:
    static const Toshi::TGUIWidgetInfo* __stdcall GetStaticWidgetInfo();

protected:
    AFossilHuntRegionMap(const AFossilHuntRegionMap& other);
    virtual const Toshi::TArray<Toshi::TGUIPropertySpec*>* GetPropertyInfoSet() const;
    virtual const Toshi::TSortedArray<Toshi::TGUIPropertySpec*, Toshi::TGUIPropertySpec::Comparator>* GetPropertyInfoOrderedSet() const;

    static Toshi::TGUIWidgetInfo* ms_widget_info;
    static Toshi::TSortedArray<Toshi::TGUIPropertySpec*, Toshi::TGUIPropertySpec::Comparator>* ms_oPropertySetOrdered;
    static Toshi::TArray<Toshi::TGUIPropertySpec*>* ms_oPropertySet;

public:
    virtual bool Serialise(PProperties* properties);
    virtual bool Deserialise(const PProperties* properties);
    virtual ~AFossilHuntRegionMap();
public:
    virtual bool OnButtonPress(Toshi::TInputInterface::InputEvent *, int);

public:
    virtual bool OnButtonRelease(Toshi::TInputInterface::InputEvent *, int);

public:
    virtual bool OnPointerMove(int, int);

public:
    virtual bool OnPointerEnter();

public:
    virtual bool OnPointerExit();

public:
    virtual void Layout(short, short);

protected:
    void MoveRecticle(Toshi::TVector2 const&);
};

#endif
