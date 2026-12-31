// TGUIInterface: runtime errors, which go to the debug output and to the listeners of the error emitter.
#define TGUIINTERFACE_EXPORTS
#include "PPropertyReader.h"
#include "TGUIInterface.h"

namespace Toshi {

void TGUIInterface::Error(const TCString& message)
{
    TWString().Format(L"Runtime error in TGUIInterface:\n\t%s", TWString(message.GetString(0)).GetString(0)).Print();
    RuntimeError error(TWString(""), TWString(message));
    m_oErrorEmitter.Throw(&error);
}

void TGUIInterface::Error(const TCString& first, const TCString& second)
{
    TWString().Format(L"Runtime error in TGUIInterface:\n\t%s", TWString(second.GetString(0)).GetString(0)).Print();
    RuntimeError error((TWString(first)), TWString(second));
    m_oErrorEmitter.Throw(&error);
}

void TGUIInterface::Error(const TWString& message)
{
    TWString().Format(L"Runtime error in TGUIInterface:\n\t%s", message.GetString(0)).Print();
    RuntimeError error(TWString(""), message);
    m_oErrorEmitter.Throw(&error);
}

void TGUIInterface::Error(const TWString& first, const TWString& second)
{
    TWString().Format(L"Runtime error in TGUIInterface:\n\t%s", second.GetString(0)).Print();
    RuntimeError error(first, second);
    m_oErrorEmitter.Throw(&error);
}

// An error of the property file reader is passed on as an error of the GUI
bool __stdcall TGUIInterface::OnReaderError(TGUIInterface* gui, PPropertyReader* reader, PPropertyReaderParseError* error)
{
    RuntimeError runtimeError(TWString(L"PPropertyReader"), TWString(TCString().Format("%s", error->m_szMessage)));
    gui->m_oErrorEmitter.Throw(&runtimeError);
    return true;
}

} // namespace Toshi
