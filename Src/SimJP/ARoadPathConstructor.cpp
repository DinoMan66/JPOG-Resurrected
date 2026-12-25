// ARoadPath (SimJP.exe): constructor and destructor, kept apart from the class factories in ARoadPath.cpp so that they call the
// constructor out of line, as the original does.
#include "ARoadPath.h"
#include "TNewDelete.h"

ARoadPath::ARoadPath()
{
}

// The path list deletes its remaining nodes.
ARoadPath::~ARoadPath()
{
}
