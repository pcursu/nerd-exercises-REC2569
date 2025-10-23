#ifndef REC2569_H
#define REC2569_H
#include "context.h"

namespace REC2569
{
	
void Initialize(size_t thread_count);
void Cleanup();

void HandleMessages(size_t thread_index, MessageHandler& message_handler);

} // namespace REC2569

#endif // REC2569_H
