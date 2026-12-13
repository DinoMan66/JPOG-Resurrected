// ASafariNetworkManager (SimJP.exe): the manager of the safari track networks.
#ifndef ASAFARINETWORKMANAGER_H
#define ASAFARINETWORKMANAGER_H
#include "TObject.h"

class ASafariNetwork;

namespace Toshi
{
class TVector2;
}

using Toshi::TClass;
using Toshi::TObject;

class ASafariNetworkManager : public Toshi::TObject
{
    TOSHI_DECLARE_CLASS(ASafariNetworkManager)

public:
    void SwitchUserControlledState(class AUnitComponent* component);
    bool Create();

private:
    ASafariNetwork* FindGateOwner(Toshi::TVector2 const&);

public:
    bool CanDemolishGate(Toshi::TVector2 const&);
};

#endif
