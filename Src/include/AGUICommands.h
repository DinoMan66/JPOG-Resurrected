// AGUICommands (SimJP.exe): the commands that GUI widgets send to the game.
#ifndef AGUICOMMANDS_H
#define AGUICOMMANDS_H

#include "TLString.h"
#include "TPString.h"
#include "TPointerMap.h"
#include "TSystem.h"

class AGUICommands
{
public:
    enum eSimJPCommandEnum { };

public:
    AGUICommands();
    ~AGUICommands();
    static Toshi::TLString __stdcall GetCommandString(eSimJPCommandEnum command);
    static Toshi::TPCString __stdcall GetCommandName(eSimJPCommandEnum command);
    static eSimJPCommandEnum __stdcall FindCommand(const Toshi::TPCString& name);
    void MapContextButtons(Toshi::TCStringPool* pool);
    void MapDirectInput(Toshi::TCStringPool* pool);
    void MapRangerHelicopterModes(Toshi::TCStringPool* pool);
    void MapOrders(Toshi::TCStringPool* pool);
    void MapFossilHunt(Toshi::TCStringPool* pool);
    void MapHeadOffice(Toshi::TCStringPool* pool);
    void MapConstruction(Toshi::TCStringPool* pool);

private:
    enum
    {
        NUM_COMMANDS = 0xA7                                 // GetCommandString: 0xA6 is the last one and has no text
    };
    struct NameHash
    {
        static unsigned int Hash(const Toshi::TPCString& name)
        {
            return Toshi::TSystem::HashString(name.GetCString().GetString(0));
        }
    };

    static AGUICommands* ms_pSingleton;

    /* 0x00 */ int* m_piTextIDs;                                                        // name: caller (GetCommandString)
    /* 0x04 */ TPointerMap<Toshi::TPCString, eSimJPCommandEnum, NameHash> m_oCommands;  // name: caller (FindCommand)
    /* 0x10 */ Toshi::TPCString m_aoNames[NUM_COMMANDS];                                // name: caller (GetCommandName)
};

#endif
