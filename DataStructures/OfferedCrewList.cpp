#include "OfferedCrewList.h"
#include <stdlib.h>

bool OfferedCrewListAdd(OfferedCrewList* list, uint32_t crewId)
{
	if (list == nullptr || crewId == 0 || list->size == SIZE_MAX)
	{
		return false;
	}

	if (OfferedCrewListContains(list, crewId))
	{
		return false;
	}

	OfferedCrewNode* node = (OfferedCrewNode*)malloc(sizeof(OfferedCrewNode));
	if (node == nullptr)
	{
		return false;
	}
	node->crewId = crewId;
	node->next = list->head;

	list->head = node;
	list->size++;
	return true;
}
bool OfferedCrewListContains(const OfferedCrewList* list, uint32_t crewId)
{
	if (list == nullptr || crewId == 0)
	{
		return false;
	}

	const OfferedCrewNode* current = list->head;
	while (current != nullptr)
	{
		if (current->crewId == crewId)
		{
			return true;
		}
		current = current->next;
	}
	return false;
}
bool OfferedCrewListRemove(OfferedCrewList* list, uint32_t crewId)
{
	if (list == nullptr || crewId == 0)
	{
		return false;
	}
	OfferedCrewNode* current = list->head;
	OfferedCrewNode* previous = nullptr;

	while (current != nullptr)
	{
		if (current->crewId == crewId)
		{
			if (previous == nullptr)
			{
				list->head = current->next;
			}
			else
			{
				previous->next = current->next;
			}
			free(current);
			list->size--;
			return true;
		}
		previous = current;
		current = current->next;
	}

	return false;
}
size_t OfferedCrewListSize(const OfferedCrewList* list)
{
	if (list == nullptr)
	{
		return 0;
	}
	return list->size;
}
bool OfferedCrewListIsEmpty(const OfferedCrewList* list)
{
	return OfferedCrewListSize(list) == 0;
}
void OfferedCrewListClear(OfferedCrewList* list)
{
	if (list == nullptr)
	{
		return;
	}

	OfferedCrewNode* current = list->head;
	while (current != nullptr)
	{
		OfferedCrewNode* next = current->next;
		free(current);
		current = next;
	}

	list->head = nullptr;
	list->size = 0;
}