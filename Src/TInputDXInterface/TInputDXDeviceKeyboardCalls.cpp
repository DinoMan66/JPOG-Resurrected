// TInputDXDeviceKeyboard: functions that call other functions of the class out of line (TU-split rule, MATCHING_NOTES).
#define TINPUTDX_EXPORTS
#include "TNewDelete.h"
#include <string.h>
#include "TInputDXInterface.h"

namespace Toshi {

BOOL __stdcall TInputDXDeviceKeyboard::EnumObjectCallback(const DIDEVICEOBJECTINSTANCEA* object, void* context)   // 0x2a60
{
    TInputDXDeviceKeyboard* keyboard = (TInputDXDeviceKeyboard*)context;
    int doodad = TranslateDXToDoodad(object->dwOfs);
    if (doodad >= 0x20000 && doodad < 0x20080)
        keyboard->m_aKeyNames[doodad - 0x20000] = TSystem::GetLocale()->GetTemporary(TWString(object->tszName));
    return DIENUM_CONTINUE;
}

} // namespace Toshi
