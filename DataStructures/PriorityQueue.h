#pragma once

#include <stdint.h>
#include <stddef.h>

// jedan cvor FIFO reda
struct PriorityQueueNode
{
	uint32_t faultId;
	PriorityQueueNode* next;
};

// red za jedan nivo prioriteta
struct PriorityQueueLevel
{
	PriorityQueueNode* head;
	PriorityQueueNode* tail;
};

// prioritetni red sa vise nivoa prioriteta
struct PriorityQueue
{
	PriorityQueueLevel* levels;
	uint32_t levelCount;
	size_t size;
};

//inicijalizacija praznog prioritetnog reda
bool PriorityQueueInit(PriorityQueue* queue, uint32_t levelCount);

//dodavanje na kraj kvar, obezvediti da nije kvar vec u redu
bool PriorityQueuePush(PriorityQueue* queue, uint32_t faultId, uint32_t priority);

//vraca prvi kvar bez uklanjanja
bool PriorityQueuePeek(const PriorityQueue* queue, uint32_t* faultId, uint32_t* priority);

// uklanja i vraca prvi kvar
bool PriorityQueuePop(PriorityQueue* queue, uint32_t* faultId, uint32_t* priority);

//uklanja kvar iz zadatog nivoa
bool PriorityQueueRemove(PriorityQueue* queue, uint32_t faultId, uint32_t priority);

//premesta kvar sa jednog na drugi prioritet
bool PriorityQueueChangePriority(PriorityQueue* queue, uint32_t faultId, uint32_t oldPriority, uint32_t newPriority);

//vraca uk broj kvarova u redu
size_t PriorityQueueSize(const PriorityQueue* queue);

//provera da li je red prazan
bool PriorityQueueIsEmpty(const PriorityQueue* queue);

//oslobadja memoriju prioritetnog reda
void PriorityQueueDestroy(PriorityQueue* queue);
