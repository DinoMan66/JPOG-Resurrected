// Z:\Toshi\Source\TGUI - TGUIDialogBlock. The original file name is not in the binary's strings.
#define TGUIINTERFACE_EXPORTS
#include "TNewDelete.h"
#include "TGUIDialogBlock.h"
#include "PProperties.h"
#include "PPropertyReader.h"
#include "PPropertyValue.h"
#include "PPropertyWriter.h"
#include "TGUIInterface.h"
#include "TGUITopLevelInfo.h"
#include "TGUIWidget.h"
#include "TSystem.h"

namespace Toshi {

TGUIDialogBlock::~TGUIDialogBlock()
{
}

TClass TGUIDialogBlock::m_sClass("TGUIDialogBlock", &PPropertyBlock::m_sClass, TGUIDialogBlock::CreateObject,
                                 TGUIDialogBlock::CreateObjectInPlace, TGUIDialogBlock::InitialiseStatic,
                                 TGUIDialogBlock::DeinitialiseStatic, 0x10000);

TClass& TGUIDialogBlock::GetClass() const
{
    return m_sClass;
}

void __stdcall TGUIDialogBlock::DeinitialiseStatic()
{
}

void __stdcall TGUIDialogBlock::InitialiseStatic()
{
}

// Blocks are created by the GUI interface, which passes itself to the constructor, so the factory functions create nothing
TObject* __stdcall TGUIDialogBlock::CreateObjectInPlace(void* memory)
{
    return 0;
}

TObject* __stdcall TGUIDialogBlock::CreateObject()
{
    return 0;
}

TPCString TGUIDialogBlock::sm_psSkuFunction;

// Makes the dialog that the block describes, and adds it to the interface for every SKU
bool TGUIDialogBlock::Load(PPropertyReader* reader)
{
    TSystem::GetCStringPool();
    PProperties* properties = reader->LoadPropertyBlock();
    if (properties != 0) {
        TGUIDeserialisable* object = TGUIDeserialisable::Create(m_pInterface, properties);
        if (!object->GetClass().IsA(TGUIWidget::m_sClass)) {
            reader->Error(TWString("Top-level dialog is not a TGUIWidget!"));
            delete properties;
            return false;
        }
        object->Deserialise(properties);
        TSumOfMinterms states;
        m_pInterface->AddTopLevelInstance(static_cast<TGUIWidget*>(object), states);
        delete properties;
    }
    return true;
}

bool TGUIDialogBlock::Save(PPropertyWriter* writer)
{
    TSystem::GetCStringPool();
    const TNodeList<TGUIInterface::TopLevelInfo>& dialogs = m_pInterface->GetTopLevelInstanceList();
    TNodeList<TGUIInterface::TopLevelInfo>::Iterator it = dialogs.Begin();
    while (it != dialogs.End()) {
        if (!writer->PutBlockHeader(GetName())) {
            return false;
        }
        PProperties properties;
        if (!it->m_oStates.IsEmpty()) {
            properties.PutProperty(sm_psSkuFunction,
                                   PPropertyValue(it->m_oStates.MakeFunctionString(TMinterm::ms_aEnglishOpNames, m_pInterface->GetSkuArray())));
        }
        it->m_pWidget->Serialise(&properties);
        if (!writer->PutPropertyBlock(&properties)) {
            return false;
        }
        ++it;
    }
    return true;
}

bool TGUIDialogBlock::sm_bInitialisedStatics = false;

TGUIDialogBlock::TGUIDialogBlock(TGUIInterface* gui)
    : PPropertyBlock(TSystem::GetCStringPool()->Get("dialog"), PRIORITY_3), m_pInterface(gui)
{
    if (!sm_bInitialisedStatics) {
        sm_psSkuFunction = TSystem::GetCStringPool()->Get("skufunction");
        sm_bInitialisedStatics = true;
    }
}

} // namespace Toshi
