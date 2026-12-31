// AInputMap (SimJP.exe): the player's control bindings.
#ifndef AINPUTMAP_H
#define AINPUTMAP_H
#include "TObject.h"
#include "TPString.h"
#include "AGUICommands.h"

#include "PPropertyValue.h"
#include "TInputInterface.h"
#include "TLString.h"
#include "TMap.h"
class AInputMap;
class AOptions;
class AOptionLoadEvent;


using Toshi::TClass;
using Toshi::TObject;

class AInputMap : public Toshi::TObject
{
    TOSHI_DECLARE_CLASS(AInputMap)

public:
    AInputMap();
    virtual ~AInputMap();

public:
    enum Property { };

    __declspec(dllexport) const PPropertyValue& GetProperty(AInputMap::Property property) const
    {
        return m_aProperties[property];
    }
    __declspec(dllexport) void SetProperty(AInputMap::Property property, const PPropertyValue& value)
    {
        m_aProperties[property] = value;
    }
    __declspec(dllexport) unsigned int GetFlags() const
    {
        return m_uiFlags;
    }
    // In-class inline: AWindowsControlsOptionsDialog::OnAcceptButtonAction writes the bits in place. name: guess
    void SetFlag(unsigned int flag, bool on)
    {
        if (on)
        {
            m_uiFlags |= flag;
        }
        else
        {
            m_uiFlags &= ~flag;
        }
    }
    // In-class inline: the original never calls it out of line (its callers read ms_pSingleton directly).
    __declspec(dllexport) static AInputMap* GetInputMap()
    {
        return ms_pSingleton;
    }
    bool IsInput(int doodad, AGUICommands::eSimJPCommandEnum command);

protected:
    static AInputMap* ms_pSingleton;
public:
    bool DeserialiseOptions(AOptions& options);
    bool Load(const char* file, Toshi::TMap<int, AGUICommands::eSimJPCommandEnum, Toshi::TComparator<int> >& map);
    bool SerialiseOptions(AOptions& options);
private:
    static bool __stdcall OnOptionLoad(AInputMap* map, AOptions* options, AOptionLoadEvent* event);

public:

private:
    typedef Toshi::TMap<int, AGUICommands::eSimJPCommandEnum, Toshi::TComparator<int> > DoodadCommandMap;
    typedef Toshi::TMap<AGUICommands::eSimJPCommandEnum, int, Toshi::TComparator<AGUICommands::eSimJPCommandEnum> > CommandDoodadMap;

    // names of the maps: caller (the function that looks something up in each)
    /* 0x04 */ DoodadCommandMap m_oCommands;
    /* 0x14 */ Toshi::TMap<int, Toshi::TLString, Toshi::TComparator<int> > m_oDoodadLabels;
    /* 0x24 */ Toshi::TMap<int, Toshi::TPCString, Toshi::TComparator<int> > m_oDoodadNames;
    /* 0x34 */ Toshi::TMap<Toshi::TPCString, int, Toshi::TPCString::Comparator> m_oNamedDoodads;
    /* 0x44 */ CommandDoodadMap m_oDoodads;
    /* 0x54 */ DoodadCommandMap m_oDisplayDoodads;
    /* 0x64 */ Toshi::TListener<AInputMap, AOptions, AOptionLoadEvent> m_oOptionLoadListener;
    /* 0x78 */ unsigned int m_uiFlags;
    /* 0x7C */ PPropertyValue m_aProperties[2];
    /* 0x8C */ Toshi::TPCString m_aoFlagNames[2];
    /* 0x94 */ Toshi::TPCString m_aoPropertyNames[2];

public:
    enum Flag
    {
    };

    __declspec(dllexport) bool IsFlagSet(AInputMap::Flag flag) const
    {
        return (m_uiFlags & (1 << flag)) != 0;
    }
    __declspec(dllexport) void ClearFlag(AInputMap::Flag flag)
    {
        m_uiFlags &= ~(1 << flag);
    }
    __declspec(dllexport) void SetFlag(AInputMap::Flag flag)
    {
        m_uiFlags |= 1 << flag;
    }
public:
    Flag FindFlag(const Toshi::TPCString& name) const;
    Toshi::TPCString GetFlagName(AInputMap::Flag flag) const;
    Toshi::TPCString GetPropertyName(AInputMap::Property property) const;

public:
    typedef Toshi::TArray<Toshi::TMap_TPair<int, AGUICommands::eSimJPCommandEnum, Toshi::TComparator<int> > >::Iterator DoodadIterator;

    void AddInputMapping(AGUICommands::eSimJPCommandEnum, int, Toshi::TInputInterface::EventType);
    AGUICommands::eSimJPCommandEnum GetNextInputMapping(int, Toshi::TArray<Toshi::TMap_TPair<int, AGUICommands::eSimJPCommandEnum, Toshi::TComparator<int> > >::Iterator &);
    int GetNextInputMapping(AGUICommands::eSimJPCommandEnum, Toshi::TArray<Toshi::TMap_TPair<AGUICommands::eSimJPCommandEnum, int, Toshi::TComparator<AGUICommands::eSimJPCommandEnum> > >::Iterator &);
    void ClearInputMapping(AGUICommands::eSimJPCommandEnum command);
    void ClearInputMapping(int doodad);
    int FindDoodad(AGUICommands::eSimJPCommandEnum);
    int FindDisplayDoodad(AGUICommands::eSimJPCommandEnum);
    int FindDoodad(Toshi::TPCString const &);
    Toshi::TLString GetMappedName(AGUICommands::eSimJPCommandEnum);
    Toshi::TLString GetDoodadLabel(int);
    Toshi::TPCString GetDoodadName(int);
    Toshi::TArray<Toshi::TMap_TPair<AGUICommands::eSimJPCommandEnum, int, Toshi::TComparator<AGUICommands::eSimJPCommandEnum> > >::Iterator FindInputMapping(AGUICommands::eSimJPCommandEnum);
    Toshi::TArray<Toshi::TMap_TPair<int, AGUICommands::eSimJPCommandEnum, Toshi::TComparator<int> > >::Iterator FindInputMapping(int);

public:
    AInputMap::Property FindProperty(const Toshi::TPCString& name) const;

public:
    void AddInputName(int doodad, int labelID, const char* name);
};

#endif
