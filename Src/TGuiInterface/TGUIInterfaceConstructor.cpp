// TGUIInterface: the constructor. It makes the reader and the writer of property files and tells both of them about the
// blocks a definition file of the GUI can have.
#define TGUIINTERFACE_EXPORTS
#include "TNewDelete.h"
#include "PPropertyReader.h"
#include "PPropertyWriter.h"
#include "TGUIDialogBlock.h"
#include "TGUIFontBlock.h"
#include "TGUIFont.h"
#include "TGUIInterface.h"
#include "TGUIStyle.h"
#include "TGUIStyleBlock.h"
#include "TGUITextureAnimationBlock.h"
#include "TGUITextureBlock.h"
#include "TGUITextureSection.h"
#include "TGUITextureSectionBlock.h"
#include "TGUITopLevelInfo.h"
#include "TGUIWidget.h"

namespace Toshi {

TGUIInterface::TGUIInterface()
    : m_pKernelInterface(0), m_pPropertyReader(0), m_pPropertyWriter(0), m_pTextureFactory(0), m_pFontFactory(0), m_pSoundFactory(0),
      m_pDefaultScreen(0), m_oErrorEmitter(this)
{
    m_pPropertyReader = new PPropertyReader;
    m_oReaderErrorListener.Connect(m_pPropertyReader->GetParseErrorEmitter(), this, OnReaderError, 0);
    m_pPropertyWriter = new PPropertyWriter;
    AddDefinitionBlock(new TGUITextureBlock(this));
    AddDefinitionBlock(new TGUIFontBlock(this));
    AddDefinitionBlock(new TGUITextureSectionBlock(this));
    AddDefinitionBlock(new TGUITextureAnimationBlock(this));
    AddDefinitionBlock(new TGUIDialogBlock(this));
    AddDefinitionBlock(new TGUIStyleBlock(this));
}

TGUIInterface::~TGUIInterface()
{
    if (m_pPropertyReader != 0) {
        delete m_pPropertyReader;
    }
    if (m_pPropertyWriter != 0) {
        delete m_pPropertyWriter;
    }
    DeleteAllScreenInstances();
    DeleteAllTopLevelInstances();
    DeleteAllStyleInstances();
    DeleteAllTextureSections();
    DeleteAllFonts();
}

} // namespace Toshi
