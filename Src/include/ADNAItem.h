// ADNAItem (SimJP.exe): a fossil or amber sample in the park's collection.
#ifndef ADNAITEM_H
#define ADNAITEM_H
#include "TFreeList.h"
#include "ADinoInfo.h"
#include "TLString.h"

namespace Toshi
{
class TGUITextureSection;
}

class ASaveData;
class ADNAItem
{
public:
    bool Serialise(ASaveData& data);
    bool Deserialise(ASaveData& data);

public:
    static Toshi::TFreeList& GetFreeList();
    static void operator delete(void* p);
    static void* operator new(size_t size, void* p);
    static void* operator new(size_t size);
    static void* operator new(size_t size, char* file, int line);
private:
    static Toshi::TFreeList ms_oFreelist;
public:
    bool IsAutoSequence() const;
    Toshi::TGUITextureSection* GetIcon() const;
    unsigned int GetFlags() const;
    int GetCRP() const;
    int GetSellValue() const;
    float GetExpiryTime() const;
    int GetDinoIndex() const;
    ADinoConstants::ItemType GetType() const;
    int GetUID() const;

    /* 0x04 */ unsigned char m_unk04[0x0C];
    /* 0x10 */ int m_iUID;
    /* 0x14 */ ADinoConstants::ItemType m_eType;
    /* 0x18 */ int m_iDinoIndex;
    /* 0x1C */ int m_iCRP;
    /* 0x20 */ ADinoConstants::Location m_eLocation;
    /* 0x24 */ float m_fExpiryTime;
    /* 0x28 */ int m_iSellValue;
    /* 0x2C */ unsigned int m_uiFlags;
    /* 0x30 */ Toshi::TGUITextureSection* m_pIcon;

public:
    bool IsFossilOrAmber() const;
    Toshi::TLString GetLocationName() const;

public:
    void SetAutoSequence(bool autoSequence);

public:
    virtual ~ADNAItem();
};

#endif
