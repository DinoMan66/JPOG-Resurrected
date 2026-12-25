// AMusterTrigger (SimJP.exe): an area where chosen dinosaurs gather.
#ifndef AMUSTERTRIGGER_H
#define AMUSTERTRIGGER_H
#include "AAreaTrigger.h"
#include "TNodeList.h"
#include "TObject.h"
#include "TPString.h"

class ASaveData;
class AActiveUnit;
class AUnit;

using Toshi::TClass;
using Toshi::TObject;

// One kind of dinosaur that a muster trigger waits for. The original does not name the class: name guess (AddRequiredDinoType).
class AMusterDinoType : public Toshi::TNodeList<AMusterDinoType>::TNode, public Toshi::TObject
{
public:
    AMusterDinoType() : m_sType(""), m_iCount(1000), m_unk1C(0), m_unk20(false) {}

    /* 0x10 */ Toshi::TCString m_sType;
    /* 0x18 */ int m_iCount;
    /* 0x1C */ int m_unk1C;
    /* 0x20 */ bool m_unk20;
};

class AMusterTrigger : public AAreaTrigger
{
    TOSHI_DECLARE_CLASS(AMusterTrigger)

public:
    AMusterTrigger();
    virtual ~AMusterTrigger();
    void AddRequiredDinoType(const Toshi::TCString& type, const int& count);
    int GetDinoCount(const Toshi::TPCString& type);
    virtual bool Serialise(ASaveData& data);
    virtual bool Deserialise(ASaveData& data);

protected:
    virtual bool IsConditionMet(float deltaTime);

private:
    /* 0x94 */ Toshi::TNodeList<AMusterDinoType> m_oDinoTypes;
    /* 0xA4 */ int m_unkA4;
};

#endif
