// PGUIRowData (PGUICore.dll): the data of one row of a table box - one state word and one parameter value
// per column. A row is a node of the table box's row list. Only the accessors are written so far.
#ifndef PGUIROWDATA_H
#define PGUIROWDATA_H
#include "PGUIAPI.h"
#include "TNodeList.h"
#include "TObject.h"

class PPropertyValue;

class PGUI_API PGUIRowData : public Toshi::TNodeList<PGUIRowData>::TNode
{
public:
    virtual ~PGUIRowData();                     // slot 0
    virtual PGUIRowData* Clone() const;         // slot 1

    PGUIRowData(int columnCount, const int parameterCounts[], unsigned int state);

    unsigned int GetState() const;
    void RemoveState(int column, unsigned int mask);
    void AddState(int column, unsigned int mask);
    void SetState(int column, unsigned int state);
    void SetState(unsigned int state);
    void AddState(unsigned int mask);
    void RemoveState(unsigned int mask);
    unsigned int GetState(int column) const;
    PPropertyValue* GetParameterValues(int column);
#ifdef PGUICORE_EXPORTS
    PPropertyValue** GetParameterValues();
#else
    // inline here: SimJP reads the member and does not import the function
    PPropertyValue** GetParameterValues() { return m_ppParameterValues; }
#endif
    int GetColumnCount() const;

protected:
    PGUIRowData(const PGUIRowData& other)
    {
        m_ppParameterValues = other.m_ppParameterValues;
        m_puStates = other.m_puStates;
    }

private:
    friend class PGUITableBox;

    int m_iColumnCount;                     // +0x10
    PPropertyValue** m_ppParameterValues;   // +0x14
    unsigned int* m_puStates;               // +0x18
};

#ifndef PGUICORE_EXPORTS
// The game has this function inline, so the original header holds it.
inline PPropertyValue* PGUIRowData::GetParameterValues(int column)
{
    return m_ppParameterValues[column];
}
#endif

#endif
