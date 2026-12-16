#include "PriorityQueue.h"
#include <stdlib.h>

static bool IsValidPriority(const PriorityQueue* queue, uint32_t priority)
{
	return queue != nullptr && queue->levels != nullptr && priority >= 1 && priority <= queue->levelCount;
}

static void AppendNode(PriorityQueueLevel* level, PriorityQueueNode* node)
{
	node->next = nullptr;
	if (level->tail == nullptr)
	{
		level->head = node; //novi cvor postaje prvi cvor reda 
	}
	else
	{
		level->tail->next = node; // prethodni posledednji cvor povezujemo da novim cvorom
	}
	level->tail = node; 
}

static PriorityQueueNode* DetachNode(PriorityQueueLevel* level, uint32_t faultId)
{
	PriorityQueueNode* current = level->head;
	PriorityQueueNode* previous = nullptr;

	while (current != nullptr)
	{
		if (current->faultId == faultId)
		{
			if (previous == nullptr) //ako prethodni ne postoji
			{
				level->head = current->next;
			}
			else
			{
				previous->next = current->next;
			}

			if (current == level->tail)
			{
				level->tail = previous;
			}

			current->next = nullptr;
			return current;
		}
		previous = current;
		current = current->next;
	}
	return nullptr;
}

bool PriorityQueueInit(PriorityQueue* queue, uint32_t levelCount)
{
	if (queue == nullptr || levelCount == 0)
	{
		return false;
	}

	//sprecavamo ponovno inicijalizovanje i prekoracenje maksimalne alokacije 
	if (queue->levels != nullptr || levelCount > SIZE_MAX / sizeof(PriorityQueueLevel))
	{
		return false;
	}

	queue->levels = (PriorityQueueLevel*)calloc(levelCount, sizeof(PriorityQueueLevel));

	if (queue->levels == nullptr)
	{
		return false;
	}

	queue->levelCount = levelCount;
	queue->size = 0;
	return true;
}

bool PriorityQueuePush(PriorityQueue* queue, uint32_t faultId, uint32_t priority)
{
	if (!IsValidPriority(queue, priority) || faultId == 0 || queue->size >= SIZE_MAX)
	{
		return false;
	}

	PriorityQueueNode* node = (PriorityQueueNode*)malloc(sizeof(PriorityQueueNode));
	//provera uspesnosti alokacije
	if (node == nullptr)
	{
		return false;
	}

	node->faultId = faultId;
	//priority - 1 jer niz pocinje od 0 indeksa a prioriteti od 1 
	PriorityQueueLevel* level = &queue->levels[priority - 1];
	AppendNode(level,node);
	queue->size++;
	return true;
}

bool PriorityQueuePeek(const PriorityQueue* queue, uint32_t* faultId, uint32_t* priority) {
	if (queue == nullptr || queue->levels == nullptr || faultId == nullptr || priority == nullptr)
	{
		return false;
	}

	uint32_t p = queue->levelCount;
	for (p; p > 0; p--)
	{
		const PriorityQueueLevel* level = &queue->levels[p - 1];

		if (level->head != nullptr)
		{
			*faultId = level->head->faultId;
			*priority = p;
			return true;
		}
	}

	return false;
}

bool PriorityQueuePop(PriorityQueue* queue, uint32_t* faultId, uint32_t* priority)
{
	if (faultId == nullptr || priority == nullptr)
	{
		return false;
	}

	uint32_t id;
	uint32_t p;

	if (!PriorityQueuePeek(queue, &id, &p))
	{
		return false;
	}
	if (!PriorityQueueRemove(queue, id, p))
	{
		return false;
	}

	*faultId = id;
	*priority = p;
	return true;
}

bool PriorityQueueRemove(PriorityQueue* queue, uint32_t faultId, uint32_t priority)
{
	if (!IsValidPriority(queue, priority))
	{
		return false;
	}

	PriorityQueueLevel* level = &queue->levels[priority - 1];
	PriorityQueueNode* node = DetachNode(level, faultId);

	if (node == nullptr)
	{
		return false;
	}

	free(node);
	queue->size--;
	return true;
}

bool PriorityQueueChangePriority(PriorityQueue* queue, uint32_t faultId, uint32_t oldPriority, uint32_t newPriority)
{
	if (!IsValidPriority(queue, oldPriority) || !IsValidPriority(queue, newPriority))
	{
		return false;
	}

	PriorityQueueLevel* oldLevel = &queue->levels[oldPriority - 1];

	if (oldPriority == newPriority)
	{
		PriorityQueueNode* current = oldLevel->head;

		while (current != nullptr)
		{
			if (current->faultId == faultId)
			{
				return true;
			}
			current = current->next;
		}

		return false;
	}

	PriorityQueueNode* node = DetachNode(oldLevel, faultId);

	if (node == nullptr)
	{
		return false;
	}

	PriorityQueueLevel* newLevel = &queue->levels[newPriority - 1];
	AppendNode(newLevel, node);
	return true;
}

size_t PriorityQueueSize(const PriorityQueue* queue)
{
	if (queue == nullptr)
	{
		return 0;
	}

	return queue->size;
}

bool PriorityQueueIsEmpty(const PriorityQueue* queue)
{
	return PriorityQueueSize(queue) == 0;
}

void PriorityQueueDestroy(PriorityQueue* queue)
{
	if (queue == nullptr || queue->levels == nullptr)
	{
		return;
	}

	for (uint32_t i = 0; i < queue->levelCount; i++)
	{
		PriorityQueueNode* current = queue->levels[i].head;

		while (current != nullptr)
		{
			PriorityQueueNode* next = current->next;
			free(current);
			current = next;
		}
	}

	free(queue->levels);
	queue->levels = nullptr;
	queue->levelCount = 0;
	queue->size = 0;
}