// ADialogCycleField (SimJP.exe): one field of a dialog.
#include "ADialogClasses.h"

bool ADialogCycleField::Deserialise(const char* data, const PProperties* properties)
{
    return ADialogLabelField::Deserialise(data, properties);
}
