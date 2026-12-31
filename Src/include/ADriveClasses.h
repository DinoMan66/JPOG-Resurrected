// The drives of the units and the groups and systems that hold them (SimJP.exe).
#ifndef ADRIVECLASSES_H
#define ADRIVECLASSES_H
#include "ADrive.h"
#include "TObject.h"
#include "TNodeWrapper.h"
#include "TNodeList.h"

class ASaveData;
class AActiveUnit;
class AUnit;

using Toshi::TClass;
using Toshi::TObject;

class ADriveGroup : public Toshi::TObject
{
    TOSHI_DECLARE_CLASS(ADriveGroup)

public:
    ADriveGroup();
    virtual ~ADriveGroup();
    virtual bool Create(const AActiveUnit& unit) = 0;
    virtual ADriveValue Result();
    virtual void UpdateDrives(const AActiveUnit& unit);
    virtual bool Serialise(ASaveData& data);
    virtual bool Deserialise(ASaveData& data);
    virtual ADriveValue CalcDriveGroup() = 0;

protected:
    /* 0x04 */ int m_iNumDrives;
    /* 0x08 */ ADrive** m_apDrives;

protected:
    void InitHysteresis(ADrive& drive, float low, float high);
    ADriveValue Hysteresis(ADrive&, float, float);

protected:
    ADriveValue Max(unsigned int, ...);

protected:
    ADriveValue Threshold(ADriveValue const&, float);
    ADriveValue Clamp(const ADriveValue& value, float maximum);
};

class ABiologicalDriveGroup : public ADriveGroup
{
    TOSHI_DECLARE_CLASS(ABiologicalDriveGroup)

public:
    virtual ADriveValue CalcDriveGroup();
    ABiologicalDriveGroup();

public:
    virtual ~ABiologicalDriveGroup();
public:
    virtual bool Create(const AActiveUnit& unit);
};

class ACommandDriveGroup : public ADriveGroup
{
    TOSHI_DECLARE_CLASS(ACommandDriveGroup)

public:
    ACommandDriveGroup();

public:
    virtual ~ACommandDriveGroup();

public:
    virtual ADriveValue CalcDriveGroup();
public:
    virtual bool Create(const AActiveUnit& unit);
};

class ADefTerritoryDrive : public ADrive
{
    TOSHI_DECLARE_CLASS(ADefTerritoryDrive)

protected:
    virtual float Avail(const AActiveUnit& unit);

public:
    ADefTerritoryDrive();

private:
    /* 0x1C */ float m_unk1C;

public:
    virtual ~ADefTerritoryDrive();
protected:
    virtual float Need(const AActiveUnit& unit);
};

class ADefecateDrive : public ADrive
{
    TOSHI_DECLARE_CLASS(ADefecateDrive)

protected:
    virtual float Need(const AActiveUnit& unit);
    virtual float Avail(const AActiveUnit& unit);

public:
    ADefecateDrive();

public:
    virtual ~ADefecateDrive();
};

class ADriveSystem : public Toshi::TObject
{
    friend class AHumanDriveSystem;
    friend class ADinosaurDriveSystem;
    TOSHI_DECLARE_CLASS(ADriveSystem)

public:
    ADriveSystem();
    virtual ~ADriveSystem();
    virtual bool Create(const AActiveUnit& unit) = 0;
    virtual unsigned char CalcPrimaryDrive();
    virtual void UpdateDrives(const AActiveUnit& unit);
    virtual bool Subsume(float urge);
    virtual bool Serialise(ASaveData& data);
    virtual bool Deserialise(ASaveData& data);

private:
    /* 0x04 */ int m_iNumDriveGroups;
    /* 0x08 */ ADriveGroup** m_apDriveGroups;
};

class ADinosaurDriveSystem : public ADriveSystem
{
    TOSHI_DECLARE_CLASS(ADinosaurDriveSystem)

public:
    ADinosaurDriveSystem();

public:
    virtual ~ADinosaurDriveSystem();
public:
    virtual bool Create(const AActiveUnit& unit);
};

class ADirectiveDriveGroup : public ADriveGroup
{
    TOSHI_DECLARE_CLASS(ADirectiveDriveGroup)

public:
    ADirectiveDriveGroup();

public:
    virtual ~ADirectiveDriveGroup();

public:
    virtual ADriveValue CalcDriveGroup();
public:
    virtual bool Create(const AActiveUnit& unit);
};

class AHumanBioDriveGroup : public ADriveGroup
{
    TOSHI_DECLARE_CLASS(AHumanBioDriveGroup)

public:
    AHumanBioDriveGroup();

public:
    virtual ~AHumanBioDriveGroup();
public:
    virtual bool Create(const AActiveUnit& unit);

public:
    virtual ADriveValue CalcDriveGroup();
};

class AHumanDriveSystem : public ADriveSystem
{
    TOSHI_DECLARE_CLASS(AHumanDriveSystem)

public:
    AHumanDriveSystem();

public:
    virtual ~AHumanDriveSystem();
public:
    virtual bool Create(const AActiveUnit& unit);
};

class AHumanPsychDriveGroup : public ADriveGroup
{
    TOSHI_DECLARE_CLASS(AHumanPsychDriveGroup)

public:
    AHumanPsychDriveGroup();

public:
    virtual ~AHumanPsychDriveGroup();
public:
    virtual bool Create(const AActiveUnit& unit);

public:
    virtual ADriveValue CalcDriveGroup();
};

class AHungerDrive : public ADrive
{
    TOSHI_DECLARE_CLASS(AHungerDrive)

public:
    AHungerDrive();

public:
    virtual ~AHungerDrive();
protected:
    virtual float Need(const AActiveUnit& unit);
    virtual float Avail(const AActiveUnit& unit);
};

class AMusterDrive : public ADrive
{
    TOSHI_DECLARE_CLASS(AMusterDrive)

protected:
    virtual float Need(const AActiveUnit& unit);

public:
    AMusterDrive();

public:
    virtual ~AMusterDrive();
protected:
    virtual float Avail(const AActiveUnit& unit);

public:
    virtual bool Deserialise(ASaveData& data);
};

class APsychologicalDriveGroup : public ADriveGroup
{
    TOSHI_DECLARE_CLASS(APsychologicalDriveGroup)

public:
    virtual ADriveValue CalcDriveGroup();
    APsychologicalDriveGroup();

public:
    virtual ~APsychologicalDriveGroup();
public:
    virtual bool Create(const AActiveUnit& unit);

public:
    virtual bool Deserialise(ASaveData& data);
};

class ASedateDrive : public ADrive
{
    TOSHI_DECLARE_CLASS(ASedateDrive)

protected:
    virtual float Avail(const AActiveUnit& unit);

public:
    ASedateDrive();

public:
    virtual ~ASedateDrive();
protected:
    virtual float Need(const AActiveUnit& unit);
};

class ASelfPreservationDriveGroup : public ADriveGroup
{
    TOSHI_DECLARE_CLASS(ASelfPreservationDriveGroup)

public:
    virtual ADriveValue CalcDriveGroup();
    ASelfPreservationDriveGroup();

public:
    virtual ~ASelfPreservationDriveGroup();
public:
    virtual bool Create(const AActiveUnit& unit);
};

class ASickDrive : public ADrive
{
    TOSHI_DECLARE_CLASS(ASickDrive)

protected:
    virtual float Avail(const AActiveUnit& unit);

public:
    ASickDrive();

public:
    virtual ~ASickDrive();
protected:
    virtual float Need(const AActiveUnit& unit);
};

class ATerritoryDrive : public ADrive
{
    TOSHI_DECLARE_CLASS(ATerritoryDrive)

protected:
    virtual float Need(const AActiveUnit& unit);

public:
    ATerritoryDrive();

public:
    virtual ~ATerritoryDrive();
protected:
    virtual float Avail(const AActiveUnit& unit);
};

class AThirstDrive : public ADrive
{
    TOSHI_DECLARE_CLASS(AThirstDrive)

public:
    AThirstDrive();

public:
    virtual ~AThirstDrive();
protected:
    virtual float Need(const AActiveUnit& unit);
    virtual float Avail(const AActiveUnit& unit);
};

#endif
