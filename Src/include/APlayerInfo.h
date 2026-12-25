// APlayerInfo (SimJP.exe): the player's money and entry fee.
#ifndef APLAYERINFO_H
#define APLAYERINFO_H
#include "TLString.h"
#include "TObject.h"
#include "TVector.h"

extern int g_8c54c4;

using Toshi::TClass;
using Toshi::TObject;

class ASaveData;
class APlayerInfo : public Toshi::TObject
{
public:
    bool Serialise(ASaveData& data);

    TOSHI_DECLARE_CLASS(APlayerInfo)

public:
    APlayerInfo();
    virtual ~APlayerInfo();
    enum MoneyType { };

    void ClearMoneyPreview();
    bool SetMoneyPreview(int cost, MoneyType type, const Toshi::TLString& description);
    bool Deserialise(ASaveData& data);
    void CheatGiveMoney(int money);
    void CheatHalveMoney();
    void SetMoneySystemEnabled(bool enabled);

public:
    bool HaveCost(int cost, MoneyType type);
    void EarnProfit(int profit, MoneyType type);
    bool CanCost(int cost, MoneyType type);
    class __declspec(dllexport) MoneyPreviewEvent
    {

private:
        /* 0x00 */ bool m_bActive;
        /* 0x04 */ int m_iPreviewValue;

    public:
        // In-class inline: the original never calls it out of line.
        MoneyPreviewEvent(bool active, int previewValue, bool canAfford,
            const Toshi::TLString& description)
            : m_bActive(active), m_iPreviewValue(previewValue), m_bCanAfford(canAfford), m_oDescription(description)
        {
        }
        MoneyPreviewEvent(const MoneyPreviewEvent& other);
        bool IsActive()
        {
            return m_bActive;
        }
        int GetPreviewValue()
        {
            return m_iPreviewValue;
        }
        bool CanAfford()
        {
            return m_bCanAfford;
        }

    private:
        /* 0x08 */ bool m_bCanAfford;
        /* 0x0C */ Toshi::TLString m_oDescription;

    public:
        Toshi::TLString GetDescription()
        {
            return m_oDescription;
        }
    };
    struct __declspec(dllexport) MoneyChangeEvent
    {
        MoneyChangeEvent(int money, int change, bool enabled) : m_iMoney(money), m_iChange(change), m_bEnabled(enabled) {}

        /* 0x00 */ int m_iMoney;             // name: caller (SetInitialMoney)
        /* 0x04 */ int m_iChange;            // name: guess
        /* 0x08 */ bool m_bEnabled;          // name: caller (the state of the money system)
    };

    Toshi::TEmitter<APlayerInfo, MoneyPreviewEvent>& GetMoneyPreviewEmitter();
    Toshi::TEmitter<APlayerInfo, MoneyChangeEvent>& GetMoneyChangeEmitter();
    // In-class inline: the original never calls it out of line.
    __declspec(dllexport) int GetPlayerMoney() const
    {
        return m_iMoney;
    }
    // In-class inline: the original never calls it out of line.
    __declspec(dllexport) unsigned int GetEntryFee() const
    {
        return m_uiEntryFee;
    }
    unsigned int GetMaxEntryFee() const;
    void Update(float deltaTime);
    void Create();
    void ModifyEntryFee(int amount);


public:
    /* 0x04 */ unsigned int m_uiEntryFee;
    /* 0x08 */ int m_iMoney;
    /* 0x0C */ signed char m_cLeftOverTaxCents;
    /* 0x0D */ bool m_bMoneySystemEnabled;        // name: caller (SetMoneySystemEnabled)
    /* 0x10 */ int m_unk10;
    /* 0x14 */ Toshi::TEmitter<APlayerInfo, MoneyChangeEvent> m_oMoneyChangeEmitter;
    /* 0x20 */ Toshi::TEmitter<APlayerInfo, MoneyPreviewEvent> m_oMoneyPreviewEmitter;

public:
    static bool IsMoneyTypeExpense(APlayerInfo::MoneyType type);
    static bool IsMoneyTypeIncome(APlayerInfo::MoneyType type);

public:
    void SetEntryFee(unsigned int);

public:
    void SetInitialMoney();
    void SetInitialMoney(int);

public:
    void AddMoneyChange(Toshi::TVector3 const&, int, bool);
};

#endif
