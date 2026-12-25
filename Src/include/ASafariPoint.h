// ASafariPoint (SimJP.exe): one node of the safari tour route.
#ifndef ASAFARIPOINT_H
#define ASAFARIPOINT_H
#include "TObject.h"
#include "AUnit.h"
#include "TCString.h"
#include "TManagedPtr.h"
#include "TNodeList.h"
#include "TVector.h"

using Toshi::TClass;
using Toshi::TObject;

class ASaveData;

// An animation that a unit plays when a safari vehicle passes the point. The original does not name the class: name guess (AddAnimationLink).
class ASafariAnimationLink : public Toshi::TNodeList<ASafariAnimationLink>::TNode, public Toshi::TObject
{
public:
    ASafariAnimationLink() {}

    /* 0x10 */ Toshi::TManagedPtr<AUnitProxy> m_oUnit;
    /* 0x14 */ Toshi::TCString m_sName;
    /* 0x1C */ float m_fLoop;                 // name: caller (the loop argument of PlayAnimExplicit)
};

class ASafariPoint : public Toshi::TNodeList<ASafariPoint>::TNode, public Toshi::TObject
{
    friend class ASafariNetwork;
    TOSHI_DECLARE_CLASS(ASafariPoint)

public:
    ASafariPoint();
    ASafariPoint(Toshi::TVector2& position);
    virtual ~ASafariPoint();
    void AddAnimationLink(AUnit* unit, Toshi::TCString name, float loop);
    void PlayLinkedAnimations();
    void SetDecalVisible(bool visible);
    void RefreshFlags();
    void RelinkGateAnimation();
    void RemoveFromTerrain();

public:
    bool IsLinkedToGate();
    __declspec(dllexport) const Toshi::TVector2& GetPosition() const
    {
        return m_oPosition;
    }
    bool VehicleShouldReduceSpeed();
    void BuildDecals();
    void Destroy();

private:
    void RemoveFlag(unsigned char flag);

private:
    /* 0x10 */ unsigned char m_ucFlags;
    /* 0x11 */ unsigned char m_unk11[3];
    /* 0x14 */ Toshi::TVector2 m_oPosition;

public:
    void SetValid(bool valid);
    void SetLinkedToGate(bool linked);
    void SetVehicleShouldReduceSpeed(bool reduce);

private:
    // In-class inline: the original never calls it out of line.
    __declspec(dllexport) bool IsFlag(unsigned char flag)
    {
        return (m_ucFlags & flag) == flag;
    }

private:
    /* 0x1C */ int m_unk1C;
    /* 0x20 */ Toshi::TNodeList<ASafariAnimationLink> m_oAnimationLinks;
public:
    virtual bool Serialise(ASaveData &);

public:
    virtual bool Deserialise(ASaveData &);

public:
    void SetPos(Toshi::TVector2 &);

private:
    void SetFlag(unsigned char flag);

private:
    bool HasExistingFlag(const unsigned int& x, const unsigned int& y);
};

#endif
