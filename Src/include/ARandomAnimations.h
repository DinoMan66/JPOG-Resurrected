// ARandomAnimations (SimJP.exe): the animations that a unit plays now and then.
#ifndef ARANDOMANIMATIONS_H
#define ARANDOMANIMATIONS_H
#include "TNodeList.h"
#include "TObject.h"
#include "AAnimatableObject.h"

using Toshi::TClass;
using Toshi::TObject;

class ARandomAnimations : public Toshi::TObject
{
    TOSHI_DECLARE_CLASS(ARandomAnimations)

public:
    // One animation that is played now and then, with the range of time to
    // wait before it plays again.
    class __declspec(dllexport) ARANode : public Toshi::TNodeList<ARANode>::TNode
    {
    public:
        ARANode(unsigned int animation, OBJECT_ANIM_STATES state, float minTime, float maxTime);
        // inline: the destructor of the list does not call it
        ~ARANode()
        {
        }

        void Update(AAnimatableObject& object, float deltaTime);
        void SetNew(unsigned int animation, OBJECT_ANIM_STATES state, float minTime, float maxTime);
        bool IsEqual(unsigned int animation, OBJECT_ANIM_STATES state);
        void SetValues(float minTime, float maxTime);

    private:
        void ResetTime();

        /* 0x0C */ float m_fMinTime;
        /* 0x10 */ float m_fMaxTime;
        /* 0x14 */ unsigned char m_unk14[0x8];
        /* 0x1C */ unsigned int m_uiAnimation;
        /* 0x20 */ OBJECT_ANIM_STATES m_eState;
    };

    ARandomAnimations(AAnimatableObject& object);
    ~ARandomAnimations();
    void Update(float deltaTime);
    void Clear();

private:
    /* 0x04 */ Toshi::TNodeList<ARANode> m_oNodes;
    /* 0x14 */ Toshi::TNodeList<ARANode> m_oFreeNodes;      // name: caller (Clear moves the nodes here)
    /* 0x24 */ AAnimatableObject& m_rObject;

public:
    void AddAnimation(const Toshi::TCString& name, OBJECT_ANIM_STATES state, float minTime, float maxTime);
};

#endif
