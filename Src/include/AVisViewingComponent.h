// AVisViewingComponent (SimJP.exe): the part of a viewing platform that visitors watch from.
#ifndef AVISVIEWINGCOMPONENT_H
#define AVISVIEWINGCOMPONENT_H
#include "AVisitorInterface.h"
#include "AEnclosureAnalyser.h"

class AAccessorTable;

using Toshi::TClass;
using Toshi::TObject;

class PPropertyValue;

class AVisViewingComponent : public Toshi::TObject
{
    TOSHI_DECLARE_CLASS(AVisViewingComponent)

public:
    virtual const AHQualities* GetDinoHabitatQualities() const;
    virtual AEnclosureAnalyser* GetEnclosureAnalyser();
    virtual AVisitorInterface::VisitorDrive GetPrimaryVisitorDrive() const;

private:
    /* 0x04 */ unsigned char m_unk04[0x24];
    /* 0x28 */ float m_fDuration;
    /* 0x2C */ AEnclosureAnalyser m_oEnclosureAnalyser;

public:
    void GetLastDinoEvent(PPropertyValue& value);
    void GetDuration(PPropertyValue& value);
    void SetDuration(const PPropertyValue& value);

protected:
    static AAccessorTable* __stdcall StaticGetAccessorTable();

public:
    virtual AAccessorTable* GetAccessorTable();

protected:
    static AAccessorTable sm_oAccessorTable;
};

#endif
