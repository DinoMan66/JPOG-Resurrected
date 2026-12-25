// ADNAItem (SimJP.exe): a fossil or amber sample in the park's collection.
#ifndef ADNAITEM_H
#define ADNAITEM_H
#include "TFreeList.h"
#include "TNodeList.h"
#include "ADinoInfo.h"
#include "TLString.h"

namespace Toshi
{
class TGUITextureSection;
}

class ADinoList;

extern float g_8c50ec;          // the market price of an item over its value
class ASaveData;
class ADNAItem : public Toshi::TNodeList<ADNAItem>::TNode
{
public:
    bool Serialise(ASaveData& data);
    bool Deserialise(ASaveData& data);

public:
    __declspec(dllexport) static Toshi::TFreeList& GetFreeList()
    {
        return ms_oFreelist;
    }
    static void operator delete(void* p);
    // In-class inlines: the original never calls them out of line.
    __declspec(dllexport) static void* operator new(size_t size, void* p)
    {
        return p;
    }
    __declspec(dllexport) static void* operator new(size_t size)
    {
        return ms_oFreelist.New(size);
    }
    __declspec(dllexport) static void* operator new(size_t size, char* file, int line)
    {
        return ms_oFreelist.New(size);
    }
private:
    static Toshi::TFreeList ms_oFreelist;
    static int ms_iNextUID;
public:
    __declspec(dllexport) bool IsAutoSequence() const
    {
        return (m_uiFlags & 1) != 0;
    }
    __declspec(dllexport) Toshi::TGUITextureSection* GetIcon() const
    {
        return m_pIcon;
    }
    __declspec(dllexport) unsigned int GetFlags() const
    {
        return m_uiFlags;
    }
    __declspec(dllexport) int GetCRP() const { return m_iCRP; }
    __declspec(dllexport) int GetBuyValue() const
    {
        return static_cast<int>(m_iSellValue * g_8c50ec);
    }
    __declspec(dllexport) int GetSellValue() const
    {
        return m_iSellValue;
    }
    __declspec(dllexport) float GetExpiryTime() const
    {
        return m_fExpiryTime;
    }
    __declspec(dllexport) int GetDinoIndex() const { return m_iDinoIndex; }
    __declspec(dllexport) ADinoConstants::ItemType GetType() const
    {
        return m_eType;
    }
    __declspec(dllexport) int GetUID() const
    {
        return m_iUID;
    }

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
    __declspec(dllexport) Toshi::TLString GetLocationName() const
    {
        return ADinoConstants::GetLocationName(m_eLocation);
    }

public:
    __declspec(dllexport) void SetAutoSequence(bool autoSequence)
    {
        m_uiFlags = (m_uiFlags & ~1) | (autoSequence == true ? 1 : 0);
    }

public:
    ADNAItem();
    ADNAItem(ADinoConstants::ItemType type, int dinoIndex, int crp, int location);
    virtual ~ADNAItem();
    ADNAItem& operator=(const ADNAItem& other);

public:
    void Create(ADinoList const &);
    ADinoConstants::ItemScore GetQuality() const;

protected:
    void CalculateMoneyValue();
};

#endif
