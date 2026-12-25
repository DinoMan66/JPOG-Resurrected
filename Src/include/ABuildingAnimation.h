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

class ALocator;

class ABuildingAnimation : public Toshi::TObject
{
    TOSHI_DECLARE_CLASS(ABuildingAnimation)

public:
    ABuildingAnimation();
    ~ABuildingAnimation();

protected:
    const AUnitBuilding& GetOwnerBuilding() const;
    AUnitBuilding& GetOwnerBuilding();

private:
    /* 0x04 */ Toshi::TManagedPtr<AUnitProxy> m_pOwnerProxy;
    /* 0x08 */ int m_iLocatorID;

protected:
    bool IsAnimationPlaying(Toshi::TPCString const&) const;

protected:
    void PlayAnimation(Toshi::TPCString const&, bool, bool);

protected:
    void PlayAnimationInstant(const Toshi::TPCString& name);


protected:
    void StopAnimation(Toshi::TPCString const&);

    // virtual functions in the original vtable order
public:
    virtual bool DoesSerialise();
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
    virtual void Create(AUnitBuilding &, int, PProperties const *);
    virtual int GetLocatorID();

public:
    ALocator * GetLocator();

public:
    static ABuildingAnimation * __stdcall CreateBuildingAnimation(AUnitBuilding &, int, PProperties const *);
};

#endif
