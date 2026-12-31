// AUnitVisitorDialog: the dialog about a visitor and the dinosaurs that the visitor has seen.
#define TOSHI_STRING_ASSIGN_NOT_INLINED
#include "UnitsClasses.h"
#include "PGUIDialog.h"
#include "PGUIRowData.h"
#include "PGUITableBox.h"
#include "TSystem.h"

// The constants are SimJP's (AConstants.h); only the accessor is needed here.
class SIMJP_API AConstants
{
public:
    static float GetFloatConstant(int constant)
    {
        return m_aFloatConstants[constant];
    }

private:
    static float m_aFloatConstants[];
};

AUnitVisitorDialog::AUnitVisitorDialog()
    : AUnitDialog("AUnitVisitorDialog", static_cast<AGUISystem::DialogLocation>(3)),
      m_fRefreshTime(0.0f),
      m_uiShownDinos(0)
{
    Toshi::TCStringPool* pool = Toshi::TSystem::GetCStringPool();
    m_oFields.InsertTail(new ADialogLabelField("VisitorName"));
    m_oFields.InsertTail(new ADialogLabelField("VisitorType"));
    m_oFields.InsertTail(new ADialogLabelField("VisitorMoney", Toshi::TSystem::GetLocale()->Get("FieldFormat_Money")));
    m_oFields.InsertTail(new ADialogLabelField("VisitorDinoSpeciesSeen"));
    m_oFields.InsertTail(new ADialogLabelField("VisitorComment"));
    m_oFields.InsertTail(new ADialogSliderField("VisitorSecurity", 0.0f, 1.0f, 0.1f, 0));
    m_oFields.InsertTail(new ADialogLabelField("VisitorDinoExp"));
    ADialogPictureField* picture = new ADialogPictureField("VisitorUmbrella");
    picture->AddPicture("icon_bubble_umbrella");
    m_oFields.InsertTail(picture);
    picture = new ADialogPictureField("VisitorSouvenir");
    picture->AddPicture("icon_bubble_souvenir");
    m_oFields.InsertTail(picture);
    picture = new ADialogPictureField("VisitorRescue");
    picture->AddPicture("icon_bubble_rescue");
    m_oFields.InsertTail(picture);
    m_pDinoList = static_cast<PGUITableBox*>(m_pDialog->FindNamedChild(pool->Get("VisitorDinoSeenList")));
    m_pDinoList->Initialise();
    m_pDinoList->SetSelectionMode(static_cast<PGUITableBox::SelectionMode>(0));
}

AUnitVisitorDialog::~AUnitVisitorDialog()
{
    m_pDinoList->Flush();
}

bool AUnitVisitorDialog::OnActivate()
{
    bool result = AUnitDialog::OnActivate();
    m_pDialog->Layout(-1, -1);
    m_pDialog->Pack();
    m_uiShownDinos = 0;
    RefreshDinoList();
    m_fRefreshTime = 0.0f;
    return result;
}

bool AUnitVisitorDialog::OnDeactivate()
{
    m_pDinoList->RemoveAllItems();
    return AUnitDialog::OnDeactivate();
}

bool AUnitVisitorDialog::OnUpdate(float deltaTime)
{
    bool result = AUnitDialog::OnUpdate(deltaTime);
    static float s_fRefreshPeriod = AConstants::GetFloatConstant(0x23D);
    m_fRefreshTime += deltaTime;
    if (m_fRefreshTime > s_fRefreshPeriod)
    {
        RefreshDinoList();
    }
    return result;
}

void AUnitVisitorDialog::AttachUnit(Toshi::TManagedPtr<AUnitProxy> unit)
{
    AUnit* newUnit = unit == 0 ? 0 : unit->m_pUnit;
    if (newUnit != GetAttachedUnit())
    {
        AUnitDialog::AttachUnit(unit);
        m_pDialog->Layout(-1, -1);
        m_pDialog->Pack();
        m_uiShownDinos = 0;
        RefreshDinoList();
    }
}

ADialogField* AUnitVisitorDialog::FindField(const char* name)
{
    for (Toshi::TNodeList<ADialogField>::Iterator it = m_oFields.Begin(); it != m_oFields.End(); ++it)
    {
        if (Toshi::TSystem::StringCompare(it->GetGUIName()->GetString(0), name, -1) == 0)
        {
            return it.Get();
        }
    }
    return 0;
}

// Lists the species the visitor has seen, best first, under a heading for each star rating, and keeps the row that was selected.
void AUnitVisitorDialog::RefreshDinoList()
{
    m_fRefreshTime = 0.0f;
    ADNAManager* dnaManager = AParkManager::GetDNAManager();
    ADinoList* dinoList = dnaManager->GetDinoList();
    AUnit* unit = GetAttachedUnit();
    if (unit == 0)
    {
        return;
    }
    unsigned int seen = static_cast<AVisitorInterface*>(unit)->GetDinoExperience().GetDinoSeenMask();
    Toshi::TLString selectedName;
    if (m_pDinoList->GetSelectedItem() != 0)
    {
        selectedName = m_pDinoList->GetSelectedItem()->GetParameterValues()[0]->GetTLString();
    }
    PGUIRowData* selectedRow = 0;
    if (seen == m_uiShownDinos && m_uiShownDinos != 0)
    {
        return;
    }
    m_pDinoList->RemoveAllItems();
    if (seen == 0)
    {
        return;
    }
    Toshi::TArray<int> types(10);
    dinoList->ExpandDinoMask(seen, types);
    dinoList->SortDinoArray(types, ADinoList::DinoCompareWorthReverse, ADinoList::DinoCompareName);
    int lastWorth = -1;
    int count = types.Count();
    for (int i = 0; i < count; i++)
    {
        const ADinoInfo* info = dinoList->GetDinoInfo(types[i]);
        int worth = info->GetWorth();
        if (worth != lastWorth)
        {
            PGUIRowData* heading = CreateDinoListStarRatingBreak(worth);
            m_pDinoList->AddItem(heading);
            lastWorth = worth;
            if (selectedName == heading->GetParameterValues()[0]->GetTLString())
            {
                selectedRow = heading;
            }
        }
        PGUIRowData* row = CreateDinoListRow(info);
        m_pDinoList->AddItem(row);
        m_pDinoList->RefreshItemList();
        if (selectedName == row->GetParameterValues()[0]->GetTLString())
        {
            selectedRow = row;
        }
    }
    if (selectedRow != 0)
    {
        m_pDinoList->SelectItem(selectedRow);
    }
}

PGUIRowData* AUnitVisitorDialog::CreateDinoListRow(const ADinoInfo* dinoInfo)
{
    const Toshi::TLString& name = dinoInfo->GetScreenName();
    int parameterCount = 1;
    PGUIRowData* row = new PGUIRowData(1, &parameterCount, 5);
    row->GetParameterValues(0)->SetTLString(name);
    return row;
}

PGUIRowData* AUnitVisitorDialog::CreateDinoListStarRatingBreak(int stars)
{
    Toshi::TLString text = ALocale::FormatTags(0x1014, PPropertyValue(stars));
    int parameterCount = 1;
    PGUIRowData* row = new PGUIRowData(1, &parameterCount, 5);
    row->GetParameterValues(0)->SetTLString(text);
    return row;
}
