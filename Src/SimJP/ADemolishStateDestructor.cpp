// ADemolishState: destructor. Here the members' string destructor is out of line, as the original calls it.
#define TOSHI_STRING_ASSIGN_NOT_INLINED
#include "AStateClasses.h"

ADemolishState::~ADemolishState()
{
}
