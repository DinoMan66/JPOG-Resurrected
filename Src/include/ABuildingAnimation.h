// ABuildingAnimation (SimJP.exe): an animation a building plays; this base version does nothing.
#ifndef ABUILDINGANIMATION_H
#define ABUILDINGANIMATION_H
#include "AUnit.h"

class ASaveData;
class AUnitBuilding;
namespace Toshi
{
class TCString;
class TPCString;
class TLightingNode;
}

using Toshi::TClass;
using Toshi::TObject;

class ABuildingAnimation : public Toshi::TObject
{
    TOSHI_DECLARE_CLASS(ABuildingAnimation)

public:
    ~ABuildingAnimation();
    virtual bool Serialise(ASaveData& data);
    virtual bool Deserialise(ASaveData& data);
    virtual void Update(float deltaTime);
    virtual bool DoesMatchAnimationName(const Toshi::TCString& name);
    virtual void Play();
    virtual void Stop();
    virtual int GetPathCodeForName(Toshi::TPCString& name);
    virtual bool CanPathUserEnter(AUnit& user, int path);
    virtual bool CanPathUserExit(AUnit& user, int path);
    virtual void PathUserEnter(AUnit& user, int path);
    virtual void PathUserExit(AUnit& user, int path);
    virtual void SetLightingNode(Toshi::TLightingNode* node);
    virtual void OnRenderChange(bool visible);

protected:
    virtual int GetLocatorID();
    const AUnitBuilding& GetOwnerBuilding() const;
    AUnitBuilding& GetOwnerBuilding();

private:
    /* 0x04 */ AUnitProxy* m_pOwnerProxy;
    /* 0x08 */ int m_iLocatorID;

protected:
    bool IsAnimationPlaying(Toshi::TPCString const&) const;

protected:
    void PlayAnimation(Toshi::TPCString const&, bool, bool);

protected:
    void PlayAnimationInstant(const Toshi::TPCString& name);

public:

protected:
    void StopAnimation(Toshi::TPCString const&);

public:
    virtual bool DoesSerialise();
};

#endif
