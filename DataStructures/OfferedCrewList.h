#pragma once

#include <stdint.h>
#include <stddef.h>

//jedan cvor liste ponudjenih ekipa
struct OfferedCrewNode
{
	uint32_t crewId;
	OfferedCrewNode* next;
};
// povezana lista sa ekipama koje su u ponudi
struct OfferedCrewList
{
	OfferedCrewNode* head;
	size_t size;
};

bool OfferedCrewListAdd(OfferedCrewList* list, uint32_t crewId);
bool OfferedCrewListContains(const OfferedCrewList* list, uint32_t crewId);
bool OfferedCrewListRemove(OfferedCrewList* list, uint32_t crewId);
size_t OfferedCrewListSize(const OfferedCrewList* list);
bool OfferedCrewListIsEmpty(const OfferedCrewList* list);
void OfferedCrewListClear(OfferedCrewList* list);
