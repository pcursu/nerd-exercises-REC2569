#ifndef REC2569_H
#define REC2569_H

#include <string>
#include <vector>

namespace REC2569
{
void GlobalInit();
void GlobalTeardown();
std::string LeCompteEstBon(unsigned target, const std::vector<unsigned> &operands);

} // namespace REC2569

#endif // REC2569_H
