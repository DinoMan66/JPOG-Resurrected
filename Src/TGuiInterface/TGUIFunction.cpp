// Z:\Toshi\Source\TGUI - the TGUIFunction classes. The original file name is not in the binary's strings;
// the code sits just before TGUIEffectManager in the DLL. 
#define TGUIINTERFACE_EXPORTS
#define TOSHI_STRING_DTOR_INLINED
#include "TNewDelete.h"
#include "PProperties.h"
#include "PPropertyValue.h"
#include "TGUIFunction.h"
#include "TSystem.h"

namespace Toshi {

// ---- TGUIFunction (abstract)

TClass TGUIFunction::m_sClass("TGUIFunction", &TObject::m_sClass, TGUIFunction::CreateObject,
                              TGUIFunction::CreateObjectInPlace, TGUIFunction::InitialiseStatic,
                              TGUIFunction::DeinitialiseStatic, 0x10000);

TClass& TGUIFunction::GetClass() const
{
    return m_sClass;
}

void __stdcall TGUIFunction::DeinitialiseStatic()
{
}

void __stdcall TGUIFunction::InitialiseStatic()
{
}

TObject* __stdcall TGUIFunction::CreateObjectInPlace(void* memory)
{
    return 0;
}

TObject* __stdcall TGUIFunction::CreateObject()
{
    return 0;
}

// ---- TGUIConstantFunction

TClass TGUIConstantFunction::m_sClass("TGUIConstantFunction", &TGUIFunction::m_sClass, TGUIConstantFunction::CreateObject,
                                      TGUIConstantFunction::CreateObjectInPlace, TGUIConstantFunction::InitialiseStatic,
                                      TGUIConstantFunction::DeinitialiseStatic, 0x10000);

TClass& TGUIConstantFunction::GetClass() const
{
    return m_sClass;
}

void __stdcall TGUIConstantFunction::DeinitialiseStatic()
{
}

void __stdcall TGUIConstantFunction::InitialiseStatic()
{
}

TObject* __stdcall TGUIConstantFunction::CreateObjectInPlace(void* memory)
{
    return new (memory) TGUIConstantFunction;
}

TObject* __stdcall TGUIConstantFunction::CreateObject()
{
    return new TGUIConstantFunction;
}

// ---- TGUISineFunction

TClass TGUISineFunction::m_sClass("TGUISineFunction", &TGUIFunction::m_sClass, TGUISineFunction::CreateObject,
                                  TGUISineFunction::CreateObjectInPlace, TGUISineFunction::InitialiseStatic,
                                  TGUISineFunction::DeinitialiseStatic, 0x10000);

TClass& TGUISineFunction::GetClass() const
{
    return m_sClass;
}

void __stdcall TGUISineFunction::DeinitialiseStatic()
{
}

void __stdcall TGUISineFunction::InitialiseStatic()
{
}

TObject* __stdcall TGUISineFunction::CreateObjectInPlace(void* memory)
{
    return new (memory) TGUISineFunction;
}

TObject* __stdcall TGUISineFunction::CreateObject()
{
    return new TGUISineFunction;
}

// ---- TGUISawtoothFunction

TClass TGUISawtoothFunction::m_sClass("TGUISawtoothFunction", &TGUIFunction::m_sClass, TGUISawtoothFunction::CreateObject,
                                      TGUISawtoothFunction::CreateObjectInPlace, TGUISawtoothFunction::InitialiseStatic,
                                      TGUISawtoothFunction::DeinitialiseStatic, 0x10000);

TClass& TGUISawtoothFunction::GetClass() const
{
    return m_sClass;
}

void __stdcall TGUISawtoothFunction::DeinitialiseStatic()
{
}

void __stdcall TGUISawtoothFunction::InitialiseStatic()
{
}

TObject* __stdcall TGUISawtoothFunction::CreateObjectInPlace(void* memory)
{
    return new (memory) TGUISawtoothFunction;
}

TObject* __stdcall TGUISawtoothFunction::CreateObject()
{
    return new TGUISawtoothFunction;
}

// ---- TGUIFunction: reading and writing

static TPCString s_oFrequencyName;
static TPCString s_oPhaseName;
static TPCString s_oScaleName;
static TPCString s_oOffsetName;

// The names are looked up the first time they are needed
static inline void CreatePropertyNames()
{
    TCStringPool* pool = TSystem::GetCStringPool();
    if (s_oFrequencyName->IsEmpty()) {
        s_oFrequencyName = pool->Get("frequency");
        s_oPhaseName = pool->Get("phase");
        s_oScaleName = pool->Get("scale");
        s_oOffsetName = pool->Get("offset");
    }
}

bool TGUIFunction::Deserialise(const PProperties* properties)
{
    CreatePropertyNames();
    const PPropertyValue* frequency = properties->GetOptionalProperty(s_oFrequencyName, PPropertyValue::TYPE_FLOAT);
    if (frequency != 0) {
        m_fInputScale = frequency->GetFloat();
    } else {
        m_fInputScale = 1.0f;
    }
    const PPropertyValue* phase = properties->GetOptionalProperty(s_oPhaseName, PPropertyValue::TYPE_FLOAT);
    if (phase != 0) {
        m_fInputOffset = phase->GetFloat();
    } else {
        m_fInputOffset = 0.0f;
    }
    const PPropertyValue* scale = properties->GetOptionalProperty(s_oScaleName, PPropertyValue::TYPE_FLOAT);
    if (scale != 0) {
        m_fOutputScale = scale->GetFloat();
    } else {
        m_fOutputScale = 1.0f;
    }
    const PPropertyValue* offset = properties->GetOptionalProperty(s_oOffsetName, PPropertyValue::TYPE_FLOAT);
    if (offset != 0) {
        m_fOutputOffset = offset->GetFloat();
    } else {
        m_fOutputOffset = 0.0f;
    }
    return true;
}

bool TGUIFunction::Serialise(PProperties* properties)
{
    CreatePropertyNames();
    properties->PutProperty(s_oFrequencyName, PPropertyValue(m_fInputScale));
    properties->PutProperty(s_oPhaseName, PPropertyValue(m_fInputOffset));
    properties->PutProperty(s_oScaleName, PPropertyValue(m_fOutputScale));
    properties->PutProperty(s_oOffsetName, PPropertyValue(m_fOutputOffset));
    return true;
}

} // namespace Toshi
