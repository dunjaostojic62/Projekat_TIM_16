#include "MinHeap.h"
#include <stdlib.h>

static bool IsInitialized(const MinHeap* heap)
{
	return heap != nullptr && heap->entries != nullptr && heap->capacity > 0 && heap->size <= heap->capacity;
}

static bool IsSmaller(const MinHeapEntry& first, const MinHeapEntry& second)
{
	if (first.deadline != second.deadline)
	{
		return first.deadline < second.deadline;
	}
	return first.faultId < second.faultId;
}

static void SwapEntries(MinHeap* heap, size_t first, size_t second)
{
	MinHeapEntry temp = heap->entries[first];

	heap->entries[first] = heap->entries[second];
	heap->entries[second] = temp;

	*heap->entries[first].heapIndex = first;
	*heap->entries[second].heapIndex = second;
}

static void SiftUp(MinHeap* heap, size_t index)
{
    while (index > 0)
    {
        size_t parent = (index - 1) / 2;

        if (!IsSmaller(heap->entries[index], heap->entries[parent]))
        {
            break;
        }

        SwapEntries(heap, index, parent);
        index = parent;
    }
}

// Moves an entry towards the leaves.
static void SiftDown(MinHeap* heap, size_t index)
{
    while (index < heap->size / 2)
    {
        size_t left = 2 * index + 1;
        size_t right = 2 * index + 2;
        size_t smallest = left;

        if (right < heap->size && IsSmaller(heap->entries[right], heap->entries[left]))
        {
            smallest = right;
        }

        if (!IsSmaller(heap->entries[smallest], heap->entries[index]))
        {
            break;
        }

        SwapEntries(heap, index, smallest);
        index = smallest;
    }
}

// Expands the dynamic array.
static bool GrowHeap(MinHeap* heap)
{
    size_t maxCapacity = SIZE_MAX / sizeof(MinHeapEntry);

    if (heap->capacity >= maxCapacity)
    {
        return false;
    }
    size_t newCapacity;

    if (heap->capacity > maxCapacity / 2)
    {
        newCapacity = maxCapacity;
    }
    else
    {
        newCapacity = heap->capacity * 2;
    }

    MinHeapEntry* newEntries = (MinHeapEntry*)realloc(heap->entries, newCapacity * sizeof(MinHeapEntry));
    if (newEntries == nullptr)
    {
        return false;
    }

    heap->entries = newEntries;
    heap->capacity = newCapacity;
    return true;
}


bool MinHeapInit(MinHeap* heap, size_t capacity)
{
    if (heap == nullptr || capacity == 0)
    {
        return false;
    }
    //provera da MinHeap heap = {}
    if (heap->entries != nullptr || heap->size != 0 || heap->capacity != 0)
    {
        return false;
    }
    if (capacity > SIZE_MAX / sizeof(MinHeapEntry))
    {
        return false;
    }

    heap->entries = (MinHeapEntry*)malloc(capacity * sizeof(MinHeapEntry));
    if (heap->entries == nullptr)
    {
        return false;
    }

    heap->size = 0;
    heap->capacity = capacity;
    return true;
}

bool MinHeapPush(MinHeap* heap, uint32_t faultId, uint64_t deadline, size_t* heapIndex)
{
    if (!IsInitialized(heap) || faultId == 0 || heapIndex == nullptr)
    {
        return false;
    }
    if (*heapIndex != MIN_HEAP_INVALID_INDEX)
    {
        return false;
    }
    if (heap->size == heap->capacity)
    {
        if (!GrowHeap(heap))
        {
            return false;
        }
    }
    size_t index = heap->size;
    heap->entries[index].faultId = faultId;
    heap->entries[index].deadline = deadline;
    heap->entries[index].heapIndex = heapIndex;

    *heapIndex = index;
    heap->size++;
    SiftUp(heap, index);
    return true;
}

bool MinHeapPeek(const MinHeap* heap, uint32_t* faultId, uint64_t* deadline)
{
    if (!IsInitialized(heap) || heap->size == 0 || faultId == nullptr || deadline == nullptr)
    {
        return false;
    }

    *faultId = heap->entries[0].faultId;
    *deadline = heap->entries[0].deadline;
    return true;
}

static void RemoveAt(MinHeap* heap, size_t index)
{
    size_t* removedIndex = heap->entries[index].heapIndex;
    size_t last = heap->size - 1;

    if (index != last)
    {
        heap->entries[index] = heap->entries[last];
        *heap->entries[index].heapIndex = index;
    }

    heap->size--;
    *removedIndex = MIN_HEAP_INVALID_INDEX;
    heap->entries[last] = {};

    if (index >= heap->size)
    {
        return;
    }
    if (index > 0 && IsSmaller(heap->entries[index], heap->entries[(index - 1) / 2]))
    {
        SiftUp(heap, index);
    }
    else
    {
        SiftDown(heap, index);
    }
}

bool MinHeapPop(MinHeap* heap, uint32_t* faultId, uint64_t* deadline)
{
    if (!MinHeapPeek(heap, faultId, deadline))
    {
        return false;
    }
    RemoveAt(heap, 0);
    return true;
}

bool MinHeapRemove(MinHeap* heap, size_t* heapIndex)
{
    if (!IsInitialized(heap) || heapIndex == nullptr)
    {
        return false;
    }

    size_t index = *heapIndex;
    if (index >= heap->size)
    {
        return false;
    }
    if (heap->entries[index].heapIndex != heapIndex)
    {
        return false;
    }
    RemoveAt(heap, index);
    return true;
}

size_t MinHeapSize(const MinHeap* heap)
{
    if (heap == nullptr)
    {
        return 0;
    }
    return heap->size;
}

bool MinHeapIsEmpty(const MinHeap* heap)
{
    return MinHeapSize(heap) == 0;
}

void MinHeapDestroy(MinHeap* heap)
{
    if (heap == nullptr)
    {
        return;
    }
    for (size_t i = 0; i < heap->size; i++)
    {
        *heap->entries[i].heapIndex = MIN_HEAP_INVALID_INDEX;
    }
    free(heap->entries);
    heap->entries = nullptr;
    heap->size = 0;
    heap->capacity = 0;
}