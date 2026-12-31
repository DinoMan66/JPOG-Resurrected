// AAttachmentObject (SimJP.exe): an object a unit carries, shown and hidden with animations.
#ifndef AATTACHMENTOBJECT_H
#define AATTACHMENTOBJECT_H
#include "AUnit.h"
#include "AActiveUnit.h"
#include "AManualInteraction.h"
#include "TManagedPtr.h"
#include "TPString.h"

#include "AAnimatableObject.h"
class AMoveAnimationSet;

// The animations of the attachment and of its owner for one show or hide. names: strings (AVisitorAllTypes::LoadAttachmentDataSection)
struct AAttachmentAnimation
{
    /* 0x00 */ ANamedAnimation m_oObjectAnim;
    /* 0x0C */ ANamedAnimation m_oOwnerAnim;
    /* 0x18 */ float m_fAttachTime;
};

// What an attachment type looks like and which animations it has
class AAttachmentObjectTypeData
{
public:
    AAttachmentObjectTypeData(int numStartData, int numEndData);   // not exported: sizes the two lists of animations
    const ANamedAnimation& GetAnimation(int index) const;       // name: guess

    /* 0x00 */ Toshi::TPCString m_oModel;                       // names: strings (AVisitorAllTypes::LoadAttachments)
    /* 0x04 */ int m_iMaterial;
    /* 0x08 */ float m_fShadowRadius;
    /* 0x0C */ unsigned char m_unk0C[0xC];
    /* 0x18 */ AAttachmentAnimation* m_pAnimations;             // name: caller (AAttachmentObject::OnRenderChange)
    /* 0x1C */ unsigned char m_unk1C[0xC];
    /* 0x28 */ AAttachmentAnimation* m_pHideAnimations;         // name: guess (LoadAttachmentDataSection reads it for the second set)
    /* 0x2C */ const AMoveAnimationSet* m_pMoveAnimationSet;    // name: caller (AAttachmentObject::Show)
};

using Toshi::TClass;
using Toshi::TObject;

class AAttachmentObject : public Toshi::TObject
{
    TOSHI_DECLARE_CLASS(AAttachmentObject)

public:
    enum State { };

    AAttachmentObject();
    const AAttachmentObjectTypeData* GetType() const;
    void ClearType();
    void SetType(const AAttachmentObjectTypeData* type);
    void Show(int animation, bool immediate);
    void Hide(int animation, bool immediate);
    void OnRenderChange(bool enabled);
    virtual ~AAttachmentObject();
    void SetOwner(AUnit& unit, Toshi::TPCString name);

    // Inline in the original: AVisitorInterface reads the state without a call,
    // and the exported copies sit after GetClass at the end of AAttachmentObject.cpp.
    __declspec(dllexport) State GetState() const
    {
        return m_eState;
    }

    __declspec(dllexport) bool IsTransitionHiding() const
    {
        return m_eState == 7;
    }

    __declspec(dllexport) bool IsTransitionShowing() const
    {
        return m_eState == 3;
    }

    __declspec(dllexport) bool IsHidden() const
    {
        return m_eState == 0;
    }

    __declspec(dllexport) bool IsShown() const
    {
        return m_eState == 4;
    }

private:
    AManualInteraction* GetManualInteraction();
    bool TryToAssignInteraction();
    void AttachObject(bool visible);
    AVisibleUnit* GetOwnerUnit() const;

private:
    class AAnimatableObject* GetOwnerAnimObject() const;

    /* 0x04 */ Toshi::TManagedPtr<AUnitProxy> m_pOwnerProxy;
    /* 0x08 */ Toshi::TPCString m_oName;                        // name: caller (SetOwner)
    /* 0x0C */ AAnimatableObject* m_pObject;                    // name: caller (OnRenderChange)
    /* 0x10 */ const AAttachmentObjectTypeData* m_pType;
    /* 0x14 */ State m_eState;
    /* 0x18 */ float m_fStateTime;
    /* 0x1C */ Toshi::TManagedPtr<AManualInteraction> m_pManualInteraction;
    /* 0x20 */ int m_iShowAnimation;                            // name: caller (Show)
    /* 0x24 */ int m_iHideAnimation;                            // name: caller (Hide)

private:
    void SetState(AAttachmentObject::State state);
};

#endif
