// AUnitIcons (SimJP.exe): the icon textures of the unit types.
#ifndef AUNITICONS_H
#define AUNITICONS_H
#include "AUnit.h"
#include "TGUIColour.h"
#include "TManagedPtr.h"
#include "TNodeList.h"
#include "TObject.h"

class AUnit;

class ASaveData;
namespace Toshi
{
class TGUIScreen;
class TGUIScreenPaintEvent;
}

using Toshi::TClass;
using Toshi::TObject;

struct AUnitIconNode : public Toshi::TNodeList<AUnitIconNode>::TNode
{
    /* 0x0C */ Toshi::TManagedPtr<AUnitProxy> m_oUnit;      // name: caller (FindIcon)
    /* 0x10 */ unsigned int m_uiFlags;
    /* 0x14 */ unsigned int m_uiScreenX;                    // name: string "NodeScreenX"
    /* 0x18 */ unsigned int m_uiScreenY;                    // name: string "NodeScreenY"
    /* 0x1C */ int m_iIconID;                               // name: string "NodeIconID"
    /* 0x20 */ float m_unk20;
};

struct AUnitAnimIconNode : public AUnitIconNode
{
    /* 0x24 */ float m_unk24;
    /* 0x28 */ float m_unk28;
    /* 0x2C */ Toshi::TGUIColour m_oColour;
    /* 0x30 */ unsigned char m_ucFrame;                     // name: caller (SetIconAnim)
    /* 0x34 */ int m_iAnim;                                 // name: caller (SetIconAnim)
};

// The pictures of one animation
struct AUnitIconAnim
{
    /* 0x00 */ unsigned char m_ucNumFrames;                 // name: guess
    /* 0x04 */ int* m_piIconIDs;                            // name: caller (SetIconAnim)
};

class AUnitIcons : public Toshi::TObject
{
    TOSHI_DECLARE_CLASS(AUnitIcons)

public:
    enum
    {
        NUM_ICONS = 21      // name: guess
    };
    enum EIconAnims { };

    AUnitIcons();

public:
    bool SetAnimColor(AUnitAnimIconNode& node, Toshi::TGUIColour& colour);
    bool SetAnimSpeed(AUnitAnimIconNode& node, float speed);

    virtual bool Serialise(ASaveData& saveData);
    bool Create();

protected:
public:
    static void __stdcall CreateIcons();
    static bool __stdcall RenderIcons(AUnitIcons*, Toshi::TGUIScreen* screen, Toshi::TGUIScreenPaintEvent* event);
protected:

public:
    // In-class inline: the original never calls it out of line.
    // In-class inline: the original never calls it out of line.
    __declspec(dllexport) static bool __stdcall GetShowInfoMode()
    {
        return (sm_fFlags & 1) != 0;
    }
    static void __stdcall SetShowInfoMode(bool show);

private:
    bool SetupDefaultAnims();

public:
    void RemoveIcon(unsigned int);

public:
    void RemoveIcon(AUnit*);

public:
    bool AddIcon(unsigned int, bool);

public:
    bool AddIcon(AUnit*, bool);

public:
    bool IsAnimated(AUnitIconNode&);

public:
    bool SetIconShowInfoMode(AUnitIconNode&, bool);
public:
    virtual bool Deserialise(ASaveData &);

public:
    bool UpdateIcon(AUnit* unit, bool show);
    AUnitAnimIconNode& AddAnimIcon(unsigned int uid, unsigned int flags);
    bool SetIconAnim(AUnitAnimIconNode& node, EIconAnims anim);
    AUnitIconNode* FindIcon(unsigned int uid);
    static void __stdcall DestroyIcons();
    virtual ~AUnitIcons();

private:
    static unsigned int sm_fFlags;
    static Toshi::TNodeList<AUnitIconNode> sm_oUnitIcons;
    static Toshi::TNodeList<AUnitIconNode> sm_oUnitIconsAnimating;
    static Toshi::TListener<AUnitIcons, Toshi::TGUIScreen, Toshi::TGUIScreenPaintEvent> sm_oGUIPaintListener;
};

#endif
