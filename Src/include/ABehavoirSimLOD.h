// ABehavoirSimLOD (SimJP.exe): the simplest level of detail for behaviour.
#ifndef ABEHAVOIRSIMLOD_H
#define ABEHAVOIRSIMLOD_H
#include "TCString.h"
#include "TObject.h"

class AActiveUnit;

class ADrivesEnumeration
{
public:
    // names: strings (scm_aDrives)
    enum DRIVES_ENUMERATION
    {
        DRIVE_INVALID = 0,
        DRIVE_IDLE = 1,
        DRIVE_DEAD = 2,
        DRIVE_INVALID2 = 3,
        DRIVE_SEDATED = 4,
        DRIVE_EAT = 5,
        DRIVE_DRINK = 6,
        DRIVE_DEFECATE = 7,
        DRIVE_SLEEP = 8,
        DRIVE_REST = 9,
        DRIVE_TERRITORY = 10,
        DRIVE_FLEE = 11,
        DRIVE_DEFEND = 12,
        DRIVE_SOCIAL = 13,
        DRIVE_COMMUNICATE = 14,
        DRIVE_MATE = 15,
        DRIVE_STRESS = 16,
        DRIVE_SICK = 17,
        DRIVE_DIRECTIVE = 18,
        DRIVE_COMMAND = 19,
        DRIVE_FLOCK = 20,
        DRIVE_LURE = 21,
        DRIVE_HURT = 22,
        DRIVE_TERRITORY2 = 23,
        DRIVE_MUSTER = 24,
        DRIVE_HUNT = 25,
        NUM_DRIVES
    };

public:
    static unsigned int __stdcall GetLocaleID(unsigned char drive);
    static unsigned char __stdcall GetID(const Toshi::TWString& name);
    static int __stdcall GetDriveEnum(const char* name);
    static const Toshi::TWString& __stdcall GetName(unsigned char drive);

private:
    static const unsigned int scm_auDrivesLocale[];
    static const Toshi::TWString scm_aDrives[];

public:
    virtual ~ADrivesEnumeration();
};

using Toshi::TClass;
using Toshi::TObject;

class ABehavoirSimLOD : public Toshi::TObject
{
    TOSHI_DECLARE_CLASS(ABehavoirSimLOD)


public:
    ABehavoirSimLOD();
    virtual ~ABehavoirSimLOD();

    // virtual functions in the original vtable order
public:
    virtual void UpdateBehaviour(AActiveUnit* unit, ADrivesEnumeration::DRIVES_ENUMERATION drive, float deltaTime);
};

#endif
