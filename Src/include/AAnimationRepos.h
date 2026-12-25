// AAnimationRepos (SimJP.exe): the store of the animations.
#ifndef AANIMATIONREPOS_H
#define AANIMATIONREPOS_H
#include "TObject.h"
#include "TCString.h"
#include "TNodeList.h"

struct AAnimationReposInitData;

using Toshi::TClass;
using Toshi::TObject;

// A set of animations that uses the animation. name: guess (UnloadAnimationSet compares the number)
struct AAnimationSetNode : public Toshi::TNodeList<AAnimationSetNode>::TNode
{
    ~AAnimationSetNode() {}

    /* 0x0C */ unsigned int m_uiSetID;
};

struct AAnimation : public Toshi::TNodeList<AAnimation>::TNode
{
    /* 0x0C */ unsigned int m_uiID;               // name: caller (UnloadAllAnimations passes it to UnloadAnimation)
    /* 0x10 */ Toshi::TCString m_oName;           // name: caller (GetAnimation compares it with the name)
    /* 0x18 */ Toshi::TNodeList<AAnimationSetNode> m_oSets;
};

class AAnimationRepos : public Toshi::TObject
{
    TOSHI_DECLARE_CLASS(AAnimationRepos)

public:
    virtual ~AAnimationRepos();

public:
    AAnimationRepos();

public:
    bool Create(const AAnimationReposInitData& data);
    bool UnloadAnimation(unsigned int id);
    AAnimation* GetAnimation(unsigned int id);
    AAnimation* GetAnimation(const Toshi::TCString& name);
    AAnimation* GetAnimation(const Toshi::TCString& name, unsigned int setID);
    unsigned int LoadAnimation(const Toshi::TCString& name, unsigned int setID);

private:
    /* 0x04 */ Toshi::TNodeList<AAnimation> m_oAnimations;
    /* 0x14 */ int m_unk14;

public:
    bool UnloadAllAnimations();

public:
    bool UnloadAnimationSet(unsigned int setID);
};

#endif
