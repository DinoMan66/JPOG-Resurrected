// AVaccinateServiceTarget (SimJP.exe): a job to vaccinate the dinosaurs.
#ifndef AVACCINATESERVICETARGET_H
#define AVACCINATESERVICETARGET_H
#include "AServiceTarget.h"
#include "AUnitDinosaur.h"

using Toshi::TClass;
using Toshi::TObject;

class ASaveData;

class AVaccinateServiceTarget : public AServiceTarget
{
    TOSHI_DECLARE_CLASS(AVaccinateServiceTarget)

public:
    bool GetVaccinate(DISEASE_TYPES type) const;
    void RemoveVaccine(DISEASE_TYPES type);
    void AddVaccine(DISEASE_TYPES type);

private:
    /* 0x28 */ bool m_abVaccinate[7];

public:
    // overloads: the compiler lays these out in reverse (see AServiceTarget)
    virtual bool IsMatch(AServiceTarget& target) const;
    virtual bool IsMatch(AUnit* unit) const;

public:
    virtual bool IsValid() const;

public:
    __declspec(dllexport) AVaccinateServiceTarget() {}
    AVaccinateServiceTarget(AUnit* unit);
    virtual ~AVaccinateServiceTarget();

public:
    virtual bool Serialise(ASaveData& data);
    virtual bool Deserialise(ASaveData& data);
};

#endif
