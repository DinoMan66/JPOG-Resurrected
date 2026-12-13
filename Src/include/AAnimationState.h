// AAnimationState (SimJP.exe): one state of a unit's animation set.
#ifndef AANIMATIONSTATE_H
#define AANIMATIONSTATE_H
#include "TNodeList.h"
#include "AAnimationRef.h"
#include "TObject.h"

enum OBJECT_MOVEMENT_STATES { };
enum OBJECT_POSTURE_STATES { };
enum OBJECT_DAMAGE_STATES { };

using Toshi::TClass;
using Toshi::TObject;

class AAnimationState : public Toshi::TObject
{
    TOSHI_DECLARE_CLASS(AAnimationState)

public:
    void RemoveAllAnimBreakpoints();
    unsigned int GetStateID() const;
    bool HasMultipleEnds() const;
    bool HasEnd() const;
    bool HasLoop() const;
    bool HasStart() const;
    bool IsModifier() const;
    unsigned int GetFirstAnimationID() const;
    unsigned int GetLastAnimationID() const;
    bool WillBlend(OBJECT_MOVEMENT_STATES movement, OBJECT_POSTURE_STATES posture, OBJECT_DAMAGE_STATES damage) const;

private:
    /* 0x04 */ Toshi::TNodeList<AAnimationRef> m_oAnimations;
    /* 0x14 */ int m_uiFlags;
    /* 0x18 */ unsigned char m_unk18[4];
    /* 0x1C */ unsigned int m_uiStateID;

public:
    enum FLAGS
    {
    };

protected:
    void SetFlag(AAnimationState::FLAGS flag, bool enable);

public:
protected:
    bool GetFlag(FLAGS flag) const;
public:
};

#endif
