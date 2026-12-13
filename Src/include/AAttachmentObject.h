// AAttachmentObject (SimJP.exe): an object a unit carries, shown and hidden with animations.
#ifndef AATTACHMENTOBJECT_H
#define AATTACHMENTOBJECT_H
#include "AUnit.h"
#include "AActiveUnit.h"

class AAttachmentObjectTypeData;
class AManualInteraction;

using Toshi::TClass;
using Toshi::TObject;

class AAttachmentObject : public Toshi::TObject
{
    TOSHI_DECLARE_CLASS(AAttachmentObject)

public:
    enum State { };

    const AAttachmentObjectTypeData* GetType() const;
    void ClearType();
    void SetType(const AAttachmentObjectTypeData* type);
    State GetState() const;
    bool IsTransitionHiding() const;
    bool IsTransitionShowing() const;
    bool IsHidden() const;
    bool IsShown() const;

private:
    AManualInteraction* GetManualInteraction();
    AVisibleUnit* GetOwnerUnit() const;

private:
    class AAnimatableObject* GetOwnerAnimObject() const;

    /* 0x04 */ AUnitProxy* m_pOwnerProxy;
    /* 0x08 */ unsigned char m_unk08[8];
    /* 0x10 */ const AAttachmentObjectTypeData* m_pType;
    /* 0x14 */ State m_eState;
    /* 0x18 */ float m_fStateTime;
    /* 0x1C */ AManualInteraction* m_pManualInteraction;

private:
    void SetState(AAttachmentObject::State state);
};

#endif
