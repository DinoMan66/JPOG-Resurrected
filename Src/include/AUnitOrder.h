// AUnitOrder (SimJP.exe): an order given to a unit.
#ifndef AUNITORDER_H
#define AUNITORDER_H
#include "TLString.h"
#include "TNodeList.h"
#include "TPString.h"

// Units.dll (SIMJP_API is set there) imports the class from SimJP.exe.
#ifdef SIMJP_API
#define AUNITORDER_API SIMJP_API
#define AUNITORDERS_API SIMJP_API
class AUnit;
#else
#define AUNITORDER_API __declspec(dllexport)
#define AUNITORDERS_API
class __multiple_inheritance AUnit;
#endif

class AUnitOrders;

class AUNITORDER_API AUnitOrder : public Toshi::TNodeList<AUnitOrder>::TNode
{
    friend class AUnitOrders;

public:
    enum Type { };

    // Whether a unit may be given the order, and the member that carries it out
    typedef bool (AUnit::*Function)();

    struct Hack
    {
        /* 0x00 */ Function m_pfnIsAllowed;
        /* 0x08 */ Function m_pfnExecute;
    };

    AUnitOrder(Type type, const Toshi::TPCString& name, const Toshi::TLString& label, Hack& hack);
    AUnitOrder(const AUnitOrder& other);
    AUnitOrder& operator=(const AUnitOrder& other);
    Type GetType() const
    {
        return m_eType;
    }
    Toshi::TLString GetLabel() const
    {
        return m_oLabel;
    }
    Toshi::TPCString GetName() const
    {
        return m_oName;
    }
    bool is_allowed(AUnit* unit) const;
    bool execute(AUnit* unit) const;

private:
    /* 0x0C */ Type m_eType;
    /* 0x10 */ Toshi::TPCString m_oName;
    /* 0x14 */ Toshi::TLString m_oLabel;
    /* 0x18 */ Hack m_oHack;
};

#endif
