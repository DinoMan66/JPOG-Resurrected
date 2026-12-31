// AActiveUnit: construction and destruction. In a file of its own: the original calls the constructors of the timers out of line.
#define AUNITTIMER_CONSTRUCTOR_NOT_INLINED
#include "AActiveUnit.h"
#include "AApplication.h"
#include "APerception.h"
#include "ARootTask.h"
#include "AUnitBehaviour.h"
#include "AUnitTerritory.h"
#include "TNewDelete.h"

extern AApplication g_oTheApp;

AActiveUnit::AActiveUnit()
    : m_pDriveManager(0),
      m_ucDrive(0),
      m_unkA5(0),
      m_unkA6(0),
      m_pBehaviour(0),
      m_pTerritory(0),
      m_pFlock(0),
      m_unkB4(0.0f),
      m_pAttachLocator(0),
      m_unkEC(1.0f),
      m_pPerception(0),
      m_iSteerEffect(0),
      m_uiActiveFlags(0),
      m_unk168(0),
      m_fVisibility(1.0f),
      m_unk170(0.0f),
      m_unk174(0.0f),
      m_unk184(0.0f),
      m_uiNoAttackFlags(0)
{
    int i;
    for (i = 0; i < 7; i++)
    {
        m_afDriveRate[i] = 0.0f;
    }
    for (i = 0; i < 13; i++)
    {
        m_afVar[i] = 0.0f;
    }
    m_oTargetPosition.Set(1.0f, 1.0f, 1.0f);
    m_fUnkB8 = g_oTheApp.GetRootTask()->GetRandom().GetFloat();
    m_unk20C = 60.0f;
}

AActiveUnit::~AActiveUnit()
{
    if (m_pPerception)
    {
        delete m_pPerception;
    }
    if (m_pDriveManager)
    {
        delete m_pDriveManager;
    }
    if (m_pBehaviour)
    {
        delete m_pBehaviour;
    }
    delete m_pTerritory;
}
