#include "REC2569.h"
#include <stdexcept>


namespace REC2569
{


void GlobalInit()
{
}

void GlobalTeardown()
{
}

void Rotate(const Bitmap& srce, Bitmap& dest, float angleDegree)
{
    UNUSED_PARAM(srce);
    UNUSED_PARAM(dest);
    UNUSED_PARAM(angleDegree);
    throw std::runtime_error("Not implemented");
}


} // namespace REC2569
