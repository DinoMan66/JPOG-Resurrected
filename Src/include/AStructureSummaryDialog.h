// AStructureSummaryDialog (SimJP.exe): the dialog that summarises a structure.
#ifndef ASTRUCTURESUMMARYDIALOG_H
#define ASTRUCTURESUMMARYDIALOG_H
#include "AGameDialog.h"
#include "TObject.h"
#include "AUnitBuilding.h"

using Toshi::TClass;
using Toshi::TObject;

class AStructureSummaryDialog : public AGameDialog
{
    TOSHI_DECLARE_CLASS(AStructureSummaryDialog)

protected:
    virtual int GetNumColumns();
    bool OnInfoAction();

protected:
    virtual void UpdateFields();
    virtual bool ShowBuilding(AUnitBuilding* building);

public:
    virtual ~AStructureSummaryDialog();

protected:
    AStructureSummaryDialog(const char* name);
};

#endif
