// TGUIInterface: runtime errors, which go to the debug output and to the listeners of the error emitter.
#define TGUIINTERFACE_EXPORTS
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

} // namespace Toshi
