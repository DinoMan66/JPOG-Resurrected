// ASecurityManager (SimJP.exe): watches the park for breakouts.
#ifndef ASECURITYMANAGER_H
#define ASECURITYMANAGER_H
#include "TObject.h"

namespace Toshi
{
class TVector3;
}

using Toshi::TClass;
using Toshi::TObject;

class ASecurityManager : public Toshi::TObject
{
    TOSHI_DECLARE_CLASS(ASecurityManager)

public:
    bool Create();

private:
    void CalculateSecurityRating();
    void AlertUserOfBreakout(const Toshi::TVector3& position);

public:
    int GetSecurityCameraCount();
};

#endif
