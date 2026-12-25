// AFossilHuntWorldMap (SimJP.exe): the map on which a fossil hunt site is chosen.
#ifndef AFOSSILHUNTWORLDMAP_H
#define AFOSSILHUNTWORLDMAP_H
#include "AFossilHuntRegionMap.h"
#include "TObject.h"

class AFossilHuntGround;
class ASaveData;
class AActiveUnit;
class AUnit;

using Toshi::TClass;
using Toshi::TObject;

class AFossilHuntWorldMap : public AFossilHuntRegionMap
{
    TOSHI_DECLARE_CLASS(AFossilHuntWorldMap)

public:
    virtual AFossilHuntWorldMap* Clone() const;
    static const Toshi::TGUIWidgetInfo* __stdcall GetStaticWidgetInfo();

protected:
    virtual const Toshi::TArray<Toshi::TGUIPropertySpec*>* GetPropertyInfoSet() const;
    virtual const Toshi::TSortedArray<Toshi::TGUIPropertySpec*, Toshi::TGUIPropertySpec::Comparator>* GetPropertyInfoOrderedSet() const;

    static Toshi::TGUIWidgetInfo* ms_widget_info;
    static Toshi::TSortedArray<Toshi::TGUIPropertySpec*, Toshi::TGUIPropertySpec::Comparator>* ms_oPropertySetOrdered;
    static Toshi::TArray<Toshi::TGUIPropertySpec*>* ms_oPropertySet;

protected:
    enum IconType { };

public:
    virtual void OnUpdate(float deltaTime);

public:
    AFossilHuntWorldMap();
    virtual ~AFossilHuntWorldMap();

protected:
    AFossilHuntWorldMap(const AFossilHuntWorldMap& other);

private:
    enum
    {
        NUM_ICONS = 4
    };

    static const char* caszIconTextureNames[NUM_ICONS];

    /* 0xA0 */ Toshi::TGUITextureSection* m_pLeftTexture;       // name: string ("FslHunt_worldmapa")
    /* 0xA4 */ Toshi::TGUITextureSection* m_pRightTexture;      // name: string ("FslHunt_worldmapb")
    /* 0xA8 */ Toshi::TGUITextureSection* m_apIcons[NUM_ICONS];
    /* 0xB8 */ Toshi::TListener<AFossilHuntWorldMap, void, void> m_oListener;    // emitter and event unknown

public:
    virtual bool Serialise(PProperties* properties);
    virtual bool Deserialise(const PProperties* properties);

public:
    virtual void Layout(short, short);

public:
    virtual bool OnButtonPress(Toshi::TInputInterface::InputEvent* event, int doodad);

private:
    AFossilHuntWorldMap::IconType GetIconTypeForGround(AFossilHuntGround* ground);
};

#endif
