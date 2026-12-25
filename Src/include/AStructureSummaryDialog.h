// AStructureSummaryDialog (SimJP.exe): the dialog that summarises a structure.
#ifndef ASTRUCTURESUMMARYDIALOG_H
#define ASTRUCTURESUMMARYDIALOG_H
#include "AGameDialog.h"
#include "TObject.h"
#include "AUnitBuilding.h"

using Toshi::TClass;
using Toshi::TObject;

#include "PGUIRowData.h"
#include "TFreeList.h"

class PGUITableBox;

namespace Toshi
{
class PGUIRowChangeEvent;
class PGUIRowSelectEvent;
class TGUIWidgetAction;
}

class AStructureSummaryDialog : public AGameDialog
{
public:
    void SelectStructure(const AUnit* unit);
    TOSHI_DECLARE_CLASS(AStructureSummaryDialog)

public:
    // One row of the table: a building.
    class RowData : public PGUIRowData
    {
        TOSHI_FREELIST_DECLARE()

        RowData(int numColumns, Toshi::TManagedPtr<AUnitProxy> building)
            : PGUIRowData(numColumns, ms_aiParameterCounts, 5), m_oBuilding(building)
        {
        }
        AUnit* f579540() const;

        static const int ms_aiParameterCounts[];

        /* 0x1C */ Toshi::TManagedPtr<AUnitProxy> m_oBuilding;
    };

public:
    AStructureSummaryDialog();

protected:
    bool OnInfoAction();

protected:
    virtual void UpdateFields();

public:
    virtual ~AStructureSummaryDialog();

protected:
    AStructureSummaryDialog(const char* name);

private:
    /* 0x64 */ PGUITableBox* m_pTable;
    /* 0x68 */ int m_unk68;
    /* 0x6C */ Toshi::TGUIWidgetAction* m_pGotoAction;          // names: guess (OnRowChange enables it)
    /* 0x70 */ Toshi::TGUIWidgetAction* m_pInfoAction;
    /* 0x74 */ Toshi::TListener<AStructureSummaryDialog, PGUITableBox, Toshi::PGUIRowChangeEvent> m_oRowChangeListener;
    /* 0x88 */ Toshi::TListener<AStructureSummaryDialog, PGUITableBox, Toshi::PGUIRowSelectEvent> m_oRowSelectListener;
    /* 0x9C */ int m_unk9C;

    // virtual functions in the original vtable order
protected:
    virtual void SetBuildingName(AUnitBuilding*, PPropertyValue&);
    virtual void SetBuildingStatusIcon(AUnitBuilding*, PPropertyValue&);
    virtual bool ShowBuilding(AUnitBuilding* building);
    virtual int GetNumColumns();
    virtual void SetRowData(AUnitBuilding*, PPropertyValue**);

public:
    virtual bool OnActivate();
    virtual bool OnDeactivate();
    virtual bool ProcessCommand(AGUICommands::eSimJPCommandEnum, Toshi::TGUIWidget *);

protected:
    bool OnGotoAction();
    void RefreshTable();
    RowData* CreateRowData(AUnitBuilding* building);

public:
    static bool __stdcall OnRowSelect(AStructureSummaryDialog* dialog, PGUITableBox* table, Toshi::PGUIRowSelectEvent* event);
    static bool __stdcall OnRowChange(AStructureSummaryDialog* dialog, PGUITableBox* table, Toshi::PGUIRowChangeEvent* event);

private:
    void Initialise();
};

#endif
