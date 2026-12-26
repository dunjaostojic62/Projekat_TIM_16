#include "MinHeapTests.h"
#include "MinHeap.h"
#include <stdio.h>

static void Check(bool condition, const char* message, int* failures)
{
    if (condition)
    {
        printf("[PASS] %s\n", message);
    }
    else
    {
        printf("[FAIL] %s\n", message);
        (*failures)++;
    }
}

// Checks heap ordering and stored indexes.
static bool IsValidHeap(const MinHeap* heap)
{
    if (heap == nullptr || heap->entries == nullptr || heap->size > heap->capacity)
    {
        return false;
    }

    for (size_t i = 0; i < heap->size; i++)
    {
        if (heap->entries[i].heapIndex == nullptr || *heap->entries[i].heapIndex != i)
        {
            return false;
        }

        if (i > 0)
        {
            size_t parent = (i - 1) / 2;
            const MinHeapEntry& child = heap->entries[i];
            const MinHeapEntry& parentEntry = heap->entries[parent];

            if (child.deadline < parentEntry.deadline)
            {
                return false;
            }
            if (child.deadline == parentEntry.deadline && child.faultId < parentEntry.faultId)
            {
                return false;
            }
        }
    }

    return true;
}

static void TestInitialization(int* failures)
{
    printf("\n--- Initialization ---\n");

    MinHeap heap = {};
    uint32_t faultId = 0;
    uint64_t deadline = 0;
    size_t index = MIN_HEAP_INVALID_INDEX;

    Check(!MinHeapInit(nullptr, 4), "Null heap rejected", failures);
    Check(!MinHeapInit(&heap, 0), "Zero capacity rejected", failures);
    Check(!MinHeapPush(&heap, 1, 100, &index), "Push before initialization rejected", failures);
    Check(MinHeapInit(&heap, 4), "Heap initialized", failures);
    Check(heap.capacity == 4, "Initial capacity correct", failures);
    Check(MinHeapIsEmpty(&heap), "Heap initially empty", failures);
    Check(!MinHeapInit(&heap, 8), "Repeated initialization rejected", failures);
    Check(!MinHeapPush(&heap, 0, 100, &index), "Fault ID 0 rejected", failures);
    Check(!MinHeapPush(&heap, 1, 100, nullptr), "Null index rejected", failures);
    Check(!MinHeapPeek(&heap, &faultId, &deadline), "Peek on empty heap rejected", failures);
    Check(!MinHeapPop(&heap, &faultId, &deadline), "Pop on empty heap rejected", failures);
    MinHeapDestroy(&heap);

    Check(heap.entries == nullptr && heap.size == 0 && heap.capacity == 0, "Heap destroyed correctly", failures);
}

static void TestDeadlineOrder(int* failures)
{
    printf("\n--- Deadline order ---\n");

    MinHeap heap = {};

    size_t index1 = MIN_HEAP_INVALID_INDEX;
    size_t index2 = MIN_HEAP_INVALID_INDEX;
    size_t index3 = MIN_HEAP_INVALID_INDEX;
    size_t index4 = MIN_HEAP_INVALID_INDEX;

    MinHeapInit(&heap, 4);

    Check(MinHeapPush(&heap, 1, 500, &index1), "Fault 1 inserted", failures);
    Check(MinHeapPush(&heap, 2, 100, &index2), "Fault 2 inserted", failures);
    Check(MinHeapPush(&heap, 3, 300, &index3), "Fault 3 inserted", failures);
    Check(MinHeapPush(&heap, 4, 100, &index4), "Fault 4 inserted", failures);
    Check(!MinHeapPush(&heap, 1, 500, &index1), "Repeated insertion rejected", failures);
    Check(IsValidHeap(&heap), "Heap ordering and indexes correct", failures);

    uint32_t faultId = 0;
    uint64_t deadline = 0;

    Check(MinHeapPeek(&heap, &faultId, &deadline) && faultId == 2 && deadline == 100, "Peek returns earliest deadline", failures);
    Check(MinHeapSize(&heap) == 4, "Peek does not remove element", failures);
    Check(MinHeapPop(&heap, &faultId, &deadline) && faultId == 2 && deadline == 100, "Fault 2 removed first", failures);
    Check(index2 == MIN_HEAP_INVALID_INDEX, "Removed index invalidated", failures);
    Check(MinHeapPop(&heap, &faultId, &deadline) && faultId == 4 && deadline == 100, "Equal deadlines ordered by fault ID", failures);
    Check(MinHeapPop(&heap, &faultId, &deadline) && faultId == 3 && deadline == 300, "Fault 3 removed next", failures);
    Check(MinHeapPop(&heap, &faultId, &deadline) && faultId == 1 && deadline == 500, "Fault 1 removed last", failures);
    Check(MinHeapIsEmpty(&heap), "Heap empty after all pops", failures);

    MinHeapDestroy(&heap);
}

static void TestRemove(int* failures)
{
    printf("\n--- Remove specific fault ---\n");

    MinHeap heap = {};
    size_t indexes[7];
    uint64_t deadlines[7] =
    {
        1, 10, 2, 11, 12, 3, 4
    };

    for (size_t i = 0; i < 7; i++)
    {
        indexes[i] = MIN_HEAP_INVALID_INDEX;
    }

    MinHeapInit(&heap, 7);

    bool allAdded = true;

    for (uint32_t i = 0; i < 7; i++)
    {
        if (!MinHeapPush(&heap, i + 1, deadlines[i], &indexes[i]))
        {
            allAdded = false;
        }
    }

    Check(allAdded, "Seven faults inserted", failures);
    Check(MinHeapRemove(&heap, &indexes[3]), "Specific fault removed", failures);
    Check(indexes[3] == MIN_HEAP_INVALID_INDEX, "Removed fault index invalidated", failures);
    Check(MinHeapSize(&heap) == 6, "Size after removal correct", failures);
    Check(IsValidHeap(&heap), "Heap valid after upward adjustment", failures);
    Check(!MinHeapRemove(&heap, &indexes[3]), "Repeated removal rejected", failures);

    size_t fakeIndex = indexes[0];

    Check(!MinHeapRemove(&heap, &fakeIndex), "Invalid index pointer rejected", failures);
    Check(MinHeapRemove(&heap, &indexes[0]), "Root removed", failures);
    Check(IsValidHeap(&heap), "Heap valid after downward adjustment", failures);

    MinHeapDestroy(&heap);

    bool allInvalidated = true;

    for (size_t i = 0; i < 7; i++)
    {
        if (indexes[i] != MIN_HEAP_INVALID_INDEX)
        {
            allInvalidated = false;
        }
    }

    Check(allInvalidated, "All indexes invalidated after destroy", failures);
}

static void TestReinsertion(int* failures)
{
    printf("\n--- Reinsertion ---\n");

    MinHeap heap = {};

    size_t index = MIN_HEAP_INVALID_INDEX;

    uint32_t faultId = 0;
    uint64_t deadline = 0;

    MinHeapInit(&heap, 2);

    Check(MinHeapPush(&heap, 1, 100, &index), "Fault inserted", failures);
    Check(MinHeapPop(&heap, &faultId, &deadline), "Expired fault removed", failures);
    Check(MinHeapPush(&heap, 1, 200, &index), "Fault reinserted with new deadline", failures);
    Check(MinHeapPeek(&heap, &faultId, &deadline) && faultId == 1 && deadline == 200, "New deadline correct", failures);
    MinHeapDestroy(&heap);
    Check(index == MIN_HEAP_INVALID_INDEX, "Index invalidated after destroy", failures);
}

static void TestLargeHeap(int* failures)
{
    printf("\n--- Large heap ---\n");

    const uint32_t COUNT = 10000;

    MinHeap heap = {};
    size_t indexes[COUNT];

    for (uint32_t i = 0; i < COUNT; i++)
    {
        indexes[i] = MIN_HEAP_INVALID_INDEX;
    }

    Check(MinHeapInit(&heap, 4), "Large heap initialized", failures);

    bool allAdded = true;

    for (uint32_t i = 0; i < COUNT; i++)
    {
        if (!MinHeapPush(&heap, i + 1, COUNT - i, &indexes[i]))
        {
            allAdded = false;
        }
    }

    Check(allAdded, "10000 faults inserted", failures);
    Check(MinHeapSize(&heap) == COUNT, "Heap contains 10000 faults", failures);
    Check(heap.capacity == 16384, "Capacity expanded correctly", failures);
    Check(IsValidHeap(&heap), "All indexes and heap ordering correct", failures);

    bool correctOrder = true;

    uint32_t faultId = 0;
    uint64_t deadline = 0;

    for (uint32_t i = 0; i < COUNT; i++)
    {
        uint32_t expectedId = COUNT - i;

        if (!MinHeapPop(&heap, &faultId, &deadline) || faultId != expectedId || deadline != i + 1)
        {
            correctOrder = false;
            break;
        }

        if (indexes[expectedId - 1] != MIN_HEAP_INVALID_INDEX)
        {
            correctOrder = false;
            break;
        }
    }

    Check(correctOrder, "10000 faults returned in correct order", failures);
    Check(MinHeapIsEmpty(&heap), "Large heap is empty", failures);

    MinHeapDestroy(&heap);
}

int RunMinHeapTests()
{
    int failures = 0;

    printf("\n=== MIN HEAP TESTS ===\n");

    TestInitialization(&failures);
    TestDeadlineOrder(&failures);
    TestRemove(&failures);
    TestReinsertion(&failures);
    TestLargeHeap(&failures);

    printf("\nFailed checks: %d\n", failures);

    if (failures == 0)
    {
        printf("ALL MIN HEAP TESTS PASSED!\n");
    }
    else
    {
        printf("MIN HEAP TESTS FAILED!\n");
    }

    return failures;
}