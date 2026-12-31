// AAnimationState (SimJP.exe): one state of a unit's animation set.
#ifndef AANIMATIONSTATE_H
#define AANIMATIONSTATE_H
#include "TNodeList.h"
#include "AAnimBreakpoint.h"
#include "AAnimationRef.h"
#include "TObject.h"
#include "TCString.h"

namespace Toshi
{
class TCString;
}

enum OBJECT_MOVEMENT_STATES { };
enum OBJECT_POSTURE_STATES { };
enum OBJECT_DAMAGE_STATES { };

using Toshi::TClass;
using Toshi::TObject;

// One animation of a state: its name, its number in the model and the breakpoints set on it
class AAnimationStateEntry : public Toshi::TNodeList<AAnimationStateEntry>::TNode
{
public:
    // Bits of m_uiFlags
    enum
    {
        FLAG_START = 1,                               // name: caller (IsStart)
        FLAG_LOOP = 2,                                // name: caller (IsLoop)
        FLAG_END = 4                                  // name: caller (IsEnd)
    };

    AAnimationStateEntry(const Toshi::TCString& name);
    void SetFlag(int flag, bool enable);              // the number of the bit. name: caller (AddAnimation)

    /* 0x0C */ Toshi::TCString m_oName;
    /* 0x14 */ unsigned int m_uiAnimationID;
    /* 0x18 */ Toshi::TNodeList<AAnimBreakpoint> m_oBreakpoints;
    /* 0x28 */ unsigned int m_uiFlags;
};

class AAnimationState : public Toshi::TObject
{
    TOSHI_DECLARE_CLASS(AAnimationState)

public:
    AAnimationState();
    virtual ~AAnimationState();
    unsigned int GetNextAnimation(unsigned int animationID) const;
    void RemoveAllAnimBreakpoints();
    Toshi::TNodeList<AAnimBreakpoint>* GetAnimBreakpoints(unsigned int animationID);
    unsigned int GetStateID() const;
    bool HasMultipleEnds() const;
    bool HasEnd() const;
    bool HasLoop() const;
    bool HasStart() const;
    bool IsModifier() const;
    bool IsStart(unsigned int animationID) const;
    bool IsLoop(unsigned int animationID) const;
    bool IsEnd(unsigned int animationID) const;
    unsigned int GetFirstAnimationID() const;
    unsigned int GetLastAnimationID() const;
    unsigned int GetAnimationID(const Toshi::TCString& name) const;
    unsigned int GetRandomAnimationID(const Toshi::TCString& name) const;
    const char* GetAnimName(unsigned int animationID) const;
    bool AddAnimBreakpoint(const Toshi::TCString& name, AAnimBreakpoint* breakpoint);
    bool WillBlend(OBJECT_MOVEMENT_STATES movement, OBJECT_POSTURE_STATES posture, OBJECT_DAMAGE_STATES damage) const;

private:
    /* 0x04 */ Toshi::TNodeList<AAnimationStateEntry> m_oAnimations;
    /* 0x14 */ int m_uiFlags;
    /* 0x18 */ int m_unk18;
    /* 0x1C */ unsigned int m_uiStateID;

public:
    enum FLAGS                          // names: caller (HasStart, HasLoop, HasEnd, HasMultipleEnds)
    {
        FLAG_START,
        FLAG_LOOP,
        FLAG_END,
        FLAG_MULTIPLE_ENDS
    };

protected:
    void SetFlag(AAnimationState::FLAGS flag, bool enable);

public:
protected:
    bool GetFlag(FLAGS flag) const;
public:

private:
    /* 0x20 */ short m_unk20;
    /* 0x22 */ short m_unk22;
    /* 0x24 */ short m_unk24;

public:
    bool NeedIdleLock() const;

public:
    bool Create(unsigned int stateID);

private:
    unsigned int GetRandomBodyAnimation() const;

public:
    void DumpAnimations() const;

public:
    void AddAnimation(Toshi::TCString const&, unsigned int);
};

#endif
