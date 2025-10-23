#ifndef REC2569_H
#define REC2569_H
#include <stdint.h>

namespace REC2569
{


void GlobalInit();
void GlobalTeardown();

class UniqueRandomGenerator
{
public:
    UniqueRandomGenerator(uint64_t N, uint64_t K);
    uint64_t GenerateOneUniqueRand();

private:
    // Some state ?
};

} // namespace REC2569

#endif // REC2569_H
