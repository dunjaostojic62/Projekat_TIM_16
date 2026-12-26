#pragma once

#include <stdint.h>
#include <stddef.h>

const size_t MIN_HEAP_INVALID_INDEX = (size_t) - 1;

struct MinHeapEntry
{
	uint32_t faultId;
	uint64_t deadline;
	size_t* heapIndex;
};

struct MinHeap
{
	MinHeapEntry* entries;
	size_t size;
	size_t capacity;
};

bool MinHeapInit(MinHeap* heap, size_t capacity);
bool MinHeapPush(MinHeap* heap, uint32_t faultId, uint64_t deadline, size_t* heapIndex);
bool MinHeapPeek(const MinHeap* heap, uint32_t* faultId, uint64_t* deadline);
bool MinHeapPop(MinHeap* heap, uint32_t* faultId, uint64_t* deadline);
bool MinHeapRemove(MinHeap* heap, size_t* heapIndex);
size_t MinHeapSize(const MinHeap* heap);
bool MinHeapIsEmpty(const MinHeap* heap);
void MinHeapDestroy(MinHeap* heap);