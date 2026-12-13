// ADialogVisibleDinosField (SimJP.exe): one field of a dialog.
#include "ADialogClasses.h"

bool ADialogVisibleDinosField::Deserialise(const char* data, const PProperties* properties)
{
    return ADialogField::Deserialise(data, properties);
}
