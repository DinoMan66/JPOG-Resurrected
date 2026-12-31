// PGUIPropertyValueFactory (PGUICore.dll): allocates and frees the property values of the menu and table items.
// There is one factory, made on first use (exported static ms_pSingleton).
#ifndef PGUIPROPERTYVALUEFACTORY_H
#define PGUIPROPERTYVALUEFACTORY_H
#include "PGUIAPI.h"
#include "PPropertyValue.h"
#include "TNewDelete.h"
#include "TObject.h"

class PGUI_API PGUIPropertyValueFactory : public Toshi::TObject
{
public:
#ifdef PGUIPROPERTYVALUEFACTORY_CTOR_NOT_INLINED      // the original calls it from the item constructors
    PGUIPropertyValueFactory();
#else
    PGUIPropertyValueFactory() {}
#endif
    virtual ~PGUIPropertyValueFactory() {}

    static PGUIPropertyValueFactory* __stdcall GetSingleton()
    {
        if (ms_pSingleton == 0) {
            ms_pSingleton = new PGUIPropertyValueFactory;
        }
        return ms_pSingleton;
    }

    PPropertyValue* AllocateValueArray(int count);
    PPropertyValue** AllocateValueArray(const int counts[], int count);
    void AllocateRowData(const int counts[], int count, PPropertyValue**& values, unsigned int*& states);
    void DeallocateValueArray(PPropertyValue* values) { delete[] values; }
    void DeallocateValueArray(int count, PPropertyValue** values);
    void DeallocateRowData(int count, PPropertyValue** values, unsigned int* states)
    {
        DeallocateValueArray(count, values);
        tfree(states);
    }

private:
    static PGUIPropertyValueFactory* ms_pSingleton;
};

#endif
