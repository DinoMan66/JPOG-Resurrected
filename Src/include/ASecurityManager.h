// ASecurityManager (SimJP.exe): watches the park for breakouts.
#ifndef ASECURITYMANAGER_H
#define ASECURITYMANAGER_H
#include "TManagedPtr.h"
#include "TVector.h"
#include "TObject.h"
#include "TNodeList.h"
class ASecurityCameraComponent;

namespace Toshi
{
class TVector3;
}

using Toshi::TClass;
using Toshi::TObject;

class AUnitProxy;
// A security camera in the manager's list
class ASecurityCameraNode : public Toshi::TNodeList<ASecurityCameraNode>::TNode
{
public:
    ASecurityCameraNode() : m_pCamera(0) {}
    ~ASecurityCameraNode() {}

    /* 0x0C */ ASecurityCameraComponent* m_pCamera;
};

class ASecurityManager : public Toshi::TObject
{
    TOSHI_DECLARE_CLASS(ASecurityManager)

public:
    virtual ~ASecurityManager();

public:
    ASecurityManager();
    bool Create();

private:
    void CalculateSecurityRating();
    void AlertUserOfBreakout(const Toshi::TVector3& position);

public:
    int GetSecurityCameraCount();

private:
    /* 0x04 */ int m_unk04;
    /* 0x08 */ Toshi::TNodeList<ASecurityCameraNode> m_oCameras;    // name: caller (AddCamera)

public:
    void AlertBreakout(const Toshi::TVector2& position, const Toshi::TManagedPtr<AUnitProxy>& unit);

public:
    void AddCamera(ASecurityCameraComponent *);
    void RemoveCamera(ASecurityCameraComponent *);
};

#endif
