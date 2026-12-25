// PGUIRowData accessors. The original file name is not in the binary's strings.
#define PGUICORE_EXPORTS
#include "PGUIRowData.h"
#include "PGUIPropertyValueFactory.h"

PGUIRowData::PGUIRowData(int columnCount, const int parameterCounts[], unsigned int state)
{
    m_iColumnCount = columnCount;
    PGUIPropertyValueFactory::GetSingleton()->AllocateRowData(parameterCounts, columnCount, m_ppParameterValues, m_puStates);
    SetState(state);
}

// The copy shares the values and states of the original; the original does not copy the column count
PGUIRowData* PGUIRowData::Clone() const
{
    return new (tmalloc(sizeof(PGUIRowData), 0, -1)) PGUIRowData(*this);
}

PGUIRowData::~PGUIRowData()
{
    if (m_ppParameterValues != 0) {
        PGUIPropertyValueFactory::GetSingleton()->DeallocateRowData(m_iColumnCount, m_ppParameterValues, m_puStates);
    }
}

// The row's own state is the state of its first column
unsigned int PGUIRowData::GetState() const
{
    return m_puStates[0];
}

void PGUIRowData::RemoveState(int column, unsigned int mask)
{
    m_puStates[column] &= ~mask;
}

void PGUIRowData::AddState(int column, unsigned int mask)
{
    m_puStates[column] |= mask;
}

void PGUIRowData::SetState(int column, unsigned int state)
{
    m_puStates[column] = state;
}

unsigned int PGUIRowData::GetState(int column) const
{
    return m_puStates[column];
}

PPropertyValue* PGUIRowData::GetParameterValues(int column)
{
    return m_ppParameterValues[column];
}

PPropertyValue** PGUIRowData::GetParameterValues()
{
    return m_ppParameterValues;
}

int PGUIRowData::GetColumnCount() const
{
    return m_iColumnCount;
}

void PGUIRowData::SetState(unsigned int state)
{
    for (int column = 0; column < m_iColumnCount; column++)
    {
        m_puStates[column] = state;
    }
}

void PGUIRowData::AddState(unsigned int mask)
{
    for (int column = 0; column < m_iColumnCount; column++)
    {
        m_puStates[column] |= mask;
    }
}

void PGUIRowData::RemoveState(unsigned int mask)
{
    for (int column = 0; column < m_iColumnCount; column++)
    {
        m_puStates[column] &= ~mask;
    }
}
