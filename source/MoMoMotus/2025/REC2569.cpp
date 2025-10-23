#include "REC2569.h"
#include <Helpers.h>
#include <stdexcept>

namespace REC2569
{

void GlobalInit()
{
}

void GlobalTeardown()
{
}

UniqueRandomGenerator::UniqueRandomGenerator(uint64_t N, uint64_t K)
{
    UNUSED_PARAM(N);
    UNUSED_PARAM(K);
    throw std::runtime_error("Not implemented");
}

uint64_t UniqueRandomGenerator::GenerateOneUniqueRand()
{
    throw std::runtime_error("Not implemented");
}

} // namespace REC2569
