// The award requirements' constructors and destructors. The base's
// destructor is in the same file, so each derived destructor takes it in.
#include "AAwardRequirement.h"
#include "AAwardVisitorEntryRequirement.h"
#include "AAwardVisitorSafetyRequirement.h"

AAwardVisitorEntryRequirement::~AAwardVisitorEntryRequirement()
{
}

AAwardVisitorSafetyRequirement::~AAwardVisitorSafetyRequirement()
{
}
