// AInputMap: the constructor.
#define TOSHI_STRING_ASSIGN_NOT_INLINED
#define TOSHI_LSTRING_ASSIGN_NOT_INLINED
#define TOSHI_LSTRING_DTOR_NOT_INLINED
#include "AInputMap.h"
#include "AApplication.h"
#include "AInputHandler.h"
#include "AOptions.h"
#include "ARootTask.h"
#include "TInputDXInterface.h"
#include "TSystem.h"

extern AApplication g_oTheApp;

// Names the options that it saves, names every button, axis and key, and loads the player's keys.
AInputMap::AInputMap()
    : m_oCommands(10), m_oDoodadLabels(10), m_oDoodadNames(10), m_oNamedDoodads(10), m_oDoodads(10), m_oDisplayDoodads(10), m_uiFlags(0)
{
    ms_pSingleton = this;
    m_uiFlags |= 2;
    m_oOptionLoadListener.Connect(AOptions::GetOptions()->GetOptionLoadEmitter(), this, OnOptionLoad, 0);
    Toshi::TCStringPool* pool = Toshi::TSystem::GetCStringPool();
    m_aoFlagNames[0] = pool->Get("InvertMouseFP");
    m_aoFlagNames[1] = pool->Get("EdgeScroll");
    m_aoPropertyNames[0] = pool->Get("MouseSensitivityFP");
    m_aoPropertyNames[1] = pool->Get("StickSensitivityFP");
    m_aProperties[0] = 1.0f;
    m_aProperties[1] = 1.0f;

    // the number of the button or key, its number in the text file and its name in the .ini files
    AddInputName(0x30001, 0x4c7c, "BUTTON_1");
    AddInputName(0x30002, 0x4c7d, "BUTTON_2");
    AddInputName(0x30003, 0x4c7e, "BUTTON_3");
    AddInputName(0x30004, 0x4c7f, "BUTTON_4");
    AddInputName(0x30005, 0x4c80, "BUTTON_5");
    AddInputName(0x30006, 0x4c81, "BUTTON_6");
    AddInputName(0x30007, 0x4c82, "BUTTON_7");
    AddInputName(0x30008, 0x4c83, "BUTTON_8");
    AddInputName(0x30009, 0x4c84, "BUTTON_WHEEL_FORWARD");
    AddInputName(0x3000a, 0x4c85, "BUTTON_WHEEL_BACKWARD");
    AddInputName(0x3000b, 0x4c86, "AXIS_CURSOR");
    AddInputName(0x3000c, 0x4c87, "AXIS_WHEEL");
    AddInputName(0x20001, 0x4c00, "VIRTSTK_DIRECTIONAL");
    AddInputName(0x20002, 0x4c2a, "VIRTKEY_SHIFT");
    AddInputName(0x20003, 0x4c1d, "VIRTKEY_CONTROL");
    AddInputName(0x20004, 0x4c38, "VIRTKEY_ALT");
    AddInputName(0x20005, 0x4c01, "KEY_ESCAPE");
    AddInputName(0x20006, 0x4c02, "KEY_1");
    AddInputName(0x20007, 0x4c03, "KEY_2");
    AddInputName(0x20008, 0x4c04, "KEY_3");
    AddInputName(0x20009, 0x4c05, "KEY_4");
    AddInputName(0x2000a, 0x4c06, "KEY_5");
    AddInputName(0x2000b, 0x4c07, "KEY_6");
    AddInputName(0x2000c, 0x4c08, "KEY_7");
    AddInputName(0x2000d, 0x4c09, "KEY_8");
    AddInputName(0x2000e, 0x4c0a, "KEY_9");
    AddInputName(0x2000f, 0x4c0b, "KEY_0");
    AddInputName(0x20010, 0x4c0c, "KEY_MINUS");
    AddInputName(0x20011, 0x4c0d, "KEY_EQUALS");
    AddInputName(0x20012, 0x4c0e, "KEY_BACK");
    AddInputName(0x20013, 0x4c0f, "KEY_TAB");
    AddInputName(0x20014, 0x4c10, "KEY_Q");
    AddInputName(0x20015, 0x4c11, "KEY_W");
    AddInputName(0x20016, 0x4c12, "KEY_E");
    AddInputName(0x20017, 0x4c13, "KEY_R");
    AddInputName(0x20018, 0x4c14, "KEY_T");
    AddInputName(0x20019, 0x4c15, "KEY_Y");
    AddInputName(0x2001a, 0x4c16, "KEY_U");
    AddInputName(0x2001b, 0x4c17, "KEY_I");
    AddInputName(0x2001c, 0x4c18, "KEY_O");
    AddInputName(0x2001d, 0x4c19, "KEY_P");
    AddInputName(0x2001e, 0x4c1a, "KEY_LBRACKET");
    AddInputName(0x2001f, 0x4c1b, "KEY_RBRACKET");
    AddInputName(0x20020, 0x4c1c, "KEY_RETURN");
    AddInputName(0x20022, 0x4c1e, "KEY_A");
    AddInputName(0x20023, 0x4c1f, "KEY_S");
    AddInputName(0x20024, 0x4c20, "KEY_D");
    AddInputName(0x20025, 0x4c21, "KEY_F");
    AddInputName(0x20026, 0x4c22, "KEY_G");
    AddInputName(0x20027, 0x4c23, "KEY_H");
    AddInputName(0x20028, 0x4c24, "KEY_J");
    AddInputName(0x20029, 0x4c25, "KEY_K");
    AddInputName(0x2002a, 0x4c26, "KEY_L");
    AddInputName(0x2002b, 0x4c27, "KEY_SEMICOLON");
    AddInputName(0x2002c, 0x4c28, "KEY_APOSTROPHE");
    AddInputName(0x2002d, 0x4c29, "KEY_GRAVE");
    AddInputName(0x2002f, 0x4c2b, "KEY_BACKSLASH");
    AddInputName(0x20030, 0x4c2c, "KEY_Z");
    AddInputName(0x20031, 0x4c2d, "KEY_X");
    AddInputName(0x20032, 0x4c2e, "KEY_C");
    AddInputName(0x20033, 0x4c2f, "KEY_V");
    AddInputName(0x20034, 0x4c30, "KEY_B");
    AddInputName(0x20035, 0x4c31, "KEY_N");
    AddInputName(0x20036, 0x4c32, "KEY_M");
    AddInputName(0x20037, 0x4c33, "KEY_COMMA");
    AddInputName(0x20038, 0x4c34, "KEY_PERIOD");
    AddInputName(0x20039, 0x4c35, "KEY_SLASH");
    AddInputName(0x2003b, 0x4c37, "KEY_MULTIPLY");
    AddInputName(0x2003d, 0x4c39, "KEY_SPACE");
    AddInputName(0x2003e, 0x4c3a, "KEY_CAPITAL");
    AddInputName(0x2003f, 0x4c3b, "KEY_F1");
    AddInputName(0x20040, 0x4c3c, "KEY_F2");
    AddInputName(0x20041, 0x4c3d, "KEY_F3");
    AddInputName(0x20042, 0x4c3e, "KEY_F4");
    AddInputName(0x20043, 0x4c3f, "KEY_F5");
    AddInputName(0x20044, 0x4c40, "KEY_F6");
    AddInputName(0x20045, 0x4c41, "KEY_F7");
    AddInputName(0x20046, 0x4c42, "KEY_F8");
    AddInputName(0x20047, 0x4c43, "KEY_F9");
    AddInputName(0x20048, 0x4c44, "KEY_F10");
    AddInputName(0x20049, 0x4c45, "KEY_NUMLOCK");
    AddInputName(0x2004a, 0x4c46, "KEY_SCROLL");
    AddInputName(0x2004b, 0x4c47, "KEY_NUMPAD7");
    AddInputName(0x2004c, 0x4c48, "KEY_NUMPAD8");
    AddInputName(0x2004d, 0x4c49, "KEY_NUMPAD9");
    AddInputName(0x2004e, 0x4c4a, "KEY_SUBTRACT");
    AddInputName(0x2004f, 0x4c4b, "KEY_NUMPAD4");
    AddInputName(0x20050, 0x4c4c, "KEY_NUMPAD5");
    AddInputName(0x20051, 0x4c4d, "KEY_NUMPAD6");
    AddInputName(0x20052, 0x4c4e, "KEY_ADD");
    AddInputName(0x20053, 0x4c4f, "KEY_NUMPAD1");
    AddInputName(0x20054, 0x4c50, "KEY_NUMPAD2");
    AddInputName(0x20055, 0x4c51, "KEY_NUMPAD3");
    AddInputName(0x20056, 0x4c52, "KEY_NUMPAD0");
    AddInputName(0x20057, 0x4c53, "KEY_DECIMAL");
    AddInputName(0x20058, 0x4c54, "KEY_F11");
    AddInputName(0x20059, 0x4c55, "KEY_F12");
    AddInputName(0x2005a, 0x4c56, "KEY_F13");
    AddInputName(0x2005b, 0x4c57, "KEY_F14");
    AddInputName(0x2005c, 0x4c58, "KEY_F15");
    AddInputName(0x2005d, 0x4c59, "KEY_KANA");
    AddInputName(0x2005e, 0x4c5a, "KEY_CONVERT");
    AddInputName(0x2005f, 0x4c5b, "KEY_NOCONVERT");
    AddInputName(0x20060, 0x4c5c, "KEY_YEN");
    AddInputName(0x20061, 0x4c5d, "KEY_NUMPADEQUALS");
    AddInputName(0x20062, 0x4c5e, "KEY_CIRCUMFLEX");
    AddInputName(0x20063, 0x4c5f, "KEY_AT");
    AddInputName(0x20064, 0x4c60, "KEY_COLON");
    AddInputName(0x20065, 0x4c61, "KEY_UNDERLINE");
    AddInputName(0x20066, 0x4c62, "KEY_KANJI");
    AddInputName(0x20067, 0x4c63, "KEY_STOP");
    AddInputName(0x20068, 0x4c64, "KEY_AX");
    AddInputName(0x20069, 0x4c65, "KEY_UNLABELED");
    AddInputName(0x2006a, 0x4c66, "KEY_NUMPADENTER");
    AddInputName(0x2006c, 0x4c68, "KEY_NUMPADCOMMA");
    AddInputName(0x2006d, 0x4c69, "KEY_DIVIDE");
    AddInputName(0x2006e, 0x4c6a, "KEY_SYSRQ");
    AddInputName(0x20071, 0x4c6c, "KEY_PAUSE");
    AddInputName(0x20070, 0x4c6d, "KEY_HOME");
    AddInputName(0x20072, 0x4c6e, "KEY_UP");
    AddInputName(0x20073, 0x4c6f, "KEY_PRIOR");
    AddInputName(0x20074, 0x4c70, "KEY_LEFT");
    AddInputName(0x20075, 0x4c71, "KEY_RIGHT");
    AddInputName(0x20076, 0x4c72, "KEY_END");
    AddInputName(0x20077, 0x4c73, "KEY_DOWN");
    AddInputName(0x20078, 0x4c74, "KEY_NEXT");
    AddInputName(0x20079, 0x4c75, "KEY_INSERT");
    AddInputName(0x2007a, 0x4c76, "KEY_DELETE");
    AddInputName(0x2007b, 0x4c77, "KEY_LWIN");
    AddInputName(0x2007c, 0x4c78, "KEY_RWIN");
    AddInputName(0x2007d, 0x4c79, "KEY_APPS");
    AddInputName(0x2007e, 0x4c7a, "KEY_POWER");
    AddInputName(0x2007f, 0x4c7b, "KEY_SLEEP");

    // the keyboard knows the names of the keys in the player's language
    Toshi::TInputDXDeviceKeyboard* keyboard =
        static_cast<Toshi::TInputDXDeviceKeyboard*>(g_oTheApp.GetRootTask()->GetInputSystem()->f667e40());
    for (int key = 0x20000; key < 0x20080; key++)
    {
        Toshi::TMap<int, Toshi::TLString, Toshi::TComparator<int> >::Iterator it = m_oDoodadLabels.FindKey(key);
        Toshi::TLString label;
        if (key == 0x20002)
        {
            label = keyboard->GetLocalisedKeyName(0x2002e);
        }
        else if (key == 0x20003)
        {
            label = keyboard->GetLocalisedKeyName(0x20021);
        }
        else if (key == 0x20004)
        {
            label = keyboard->GetLocalisedKeyName(0x2003c);
        }
        else
        {
            label = keyboard->GetLocalisedKeyName(key);
        }
        if (it.IsValid() && !label.GetLocalisedString().IsEmpty())
        {
            it->m_oValue = label;
        }
    }
    Load("Data/GUI/Controls.ini", m_oCommands);
    Load("Data/GUI/ControlsDisplay.ini", m_oDisplayDoodads);
}
