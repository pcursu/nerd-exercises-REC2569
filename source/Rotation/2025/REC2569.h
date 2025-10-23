#ifndef REC2569_H
#define REC2569_H

#include <Helpers.h>

namespace REC2569
{
    using ::nerd_recruitment::Bitmap;

    void GlobalInit();
    void GlobalTeardown();

    void Rotate(const Bitmap& srce, Bitmap& dest, float angleDegree);
}

#endif // REC2569_H
