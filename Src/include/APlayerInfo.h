// APlayerInfo (SimJP.exe): the player's money and entry fee.
#ifndef APLAYERINFO_H
#define APLAYERINFO_H
#include "TLString.h"
#include "TObject.h"

extern unsigned int g_8c54c4;

using Toshi::TClass;
using Toshi::TObject;

class ASaveData;
class APlayerInfo : public Toshi::TObject
{
public:
    bool Serialise(ASaveData& data);

    TOSHI_DECLARE_CLASS(APlayerInfo)

public:
    enum MoneyType { };
    bool HaveCost(int cost, MoneyType type);
    class MoneyPreviewEvent
    {

private:
        /* 0x00 */ bool m_bActive;
        /* 0x04 */ int m_iPreviewValue;

    public:
        MoneyPreviewEvent(bool active, int previewValue, bool canAfford, const Toshi::TLString& description);
        MoneyPreviewEvent(const MoneyPreviewEvent& other);
        bool IsActive();
        int GetPreviewValue();
        bool CanAfford();

    private:
        /* 0x08 */ bool m_bCanAfford;
        /* 0x0C */ Toshi::TLString m_oDescription;

    public:
        Toshi::TLString GetDescription();
    };
    struct MoneyChangeEvent
    {
        MoneyChangeEvent& operator=(const MoneyChangeEvent& other);

        /* 0x00 */ int m_unk00;
        /* 0x04 */ int m_unk04;
        /* 0x08 */ int m_unk08;
    };

    Toshi::TEmitter<APlayerInfo, MoneyPreviewEvent>& GetMoneyPreviewEmitter();
    Toshi::TEmitter<APlayerInfo, MoneyChangeEvent>& GetMoneyChangeEmitter();
    int GetPlayerMoney() const;
    unsigned int GetEntryFee() const;
    unsigned int GetMaxEntryFee() const;
    void Update(float deltaTime);
    void Create();
    void ModifyEntryFee(int amount);

    void f5d6020();

public:
    /* 0x04 */ unsigned int m_uiEntryFee;
    /* 0x08 */ int m_iMoney;
    /* 0x0C */ signed char m_cLeftOverTaxCents;
    /* 0x0D */ unsigned char m_unk0D[3];
    /* 0x10 */ int m_unk10;
    /* 0x14 */ Toshi::TEmitter<APlayerInfo, MoneyChangeEvent> m_oMoneyChangeEmitter;
    /* 0x20 */ Toshi::TEmitter<APlayerInfo, MoneyPreviewEvent> m_oMoneyPreviewEmitter;

public:
    static bool IsMoneyTypeExpense(APlayerInfo::MoneyType type);
    static bool IsMoneyTypeIncome(APlayerInfo::MoneyType type);

public:
    void SetEntryFee(unsigned int);
};

#endif
