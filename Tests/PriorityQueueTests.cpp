#include "PriorityQueueTests.h"
#include "PriorityQueue.h"
#include <stdio.h>

static bool Check(bool condition, const char* message, int* failures)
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
	return condition;
}

static void TestInitialization(int* failures)
{
	PriorityQueue queue = {};
	uint32_t id = 0;
	uint32_t priority = 0;

	Check(!PriorityQueueInit(nullptr, 3), "Null queue rejected", failures);
	Check(!PriorityQueueInit(&queue, 0), "Zero levels rejected", failures);
	if(!Check(PriorityQueueInit(&queue, 3), "Queue initialized", failures))
		return;
	Check(PriorityQueueIsEmpty(&queue), "Queue is initially empty", failures);
	Check(PriorityQueueSize(&queue) == 0, "Initial size is zero", failures);
	Check(!PriorityQueueInit(&queue, 3), "Repeated initialization rejected", failures);
	Check(!PriorityQueuePush(&queue, 1, 0), "Priority 0 rejected", failures);
	Check(!PriorityQueuePush(&queue, 1, 4), "Priority 4 rejected", failures);
	Check(!PriorityQueuePush(&queue, 0, 1),	"Fault ID 0 rejected", failures);
	Check(!PriorityQueuePeek(&queue, &id, &priority), "Peek on empty queue rejected", failures);
	Check(!PriorityQueuePop(&queue, &id, &priority), "Pop on empty queue rejected", failures);

	PriorityQueueDestroy(&queue);
	Check(queue.levels == nullptr && queue.levelCount == 0 && queue.size == 0, "Queue destroyed correctly", failures);
}

// Test prioriteta, FIFO redosleda i Peek operacije.
static void TestPriorityAndFIFO(int* failures)
{
    PriorityQueue queue = {};

    if (!Check(PriorityQueueInit(&queue, 3), "Queue initialized", failures))
        return;
    Check(PriorityQueuePush(&queue, 101, 1), "Added fault 101", failures);
    Check(PriorityQueuePush(&queue, 102, 3), "Added fault 102", failures);
    Check(PriorityQueuePush(&queue, 103, 2), "Added fault 103", failures);
    Check(PriorityQueuePush(&queue, 104, 3), "Added fault 104", failures);
    Check(PriorityQueuePush(&queue, 105, 1), "Added fault 105", failures);

    uint32_t id = 0;
    uint32_t priority = 0;

    Check(PriorityQueuePeek(&queue, &id, &priority) && id == 102 && priority == 3, "Peek returns highest priority", failures);
    Check(PriorityQueueSize(&queue) == 5, "Peek does not remove element", failures);

    uint32_t expectedIds[] = { 102, 104, 103, 101, 105 };
    uint32_t expectedPriorities[] = { 3, 3, 2, 1, 1 };

    bool correctOrder = true;

    for (int i = 0; i < 5; i++)
    {
        if (!PriorityQueuePop(&queue, &id, &priority) || id != expectedIds[i]  || priority != expectedPriorities[i])
        {
            correctOrder = false;
            break;
        }
    }

    Check(correctOrder, "Correct priority and FIFO order", failures);
    Check(PriorityQueueIsEmpty(&queue), "Queue empty after all pops", failures);

    PriorityQueueDestroy(&queue);
}

// Test uklanjanja konkretnog kvara.
static void TestRemove(int* failures)
{
    PriorityQueue queue = {};

    if (!Check(PriorityQueueInit(&queue, 3),"Queue initialized", failures))
        return;

    bool inserted =
        PriorityQueuePush(&queue, 10, 2) &&
        PriorityQueuePush(&queue, 20, 2) &&
        PriorityQueuePush(&queue, 30, 2) &&
        PriorityQueuePush(&queue, 40, 2);

    if (!Check(inserted, "Four faults added", failures))
    {
        PriorityQueueDestroy(&queue);
        return;
    }
    Check(PriorityQueueRemove(&queue, 20, 2), "Middle node removed", failures);
    Check(PriorityQueueRemove(&queue, 10, 2), "First node removed", failures);
    Check(PriorityQueueRemove(&queue, 40, 2), "Last node removed", failures);
    Check(queue.levels[1].head != nullptr && queue.levels[1].head == queue.levels[1].tail &&  queue.levels[1].head->faultId == 30, 
        "Head and tail correctly updated", failures);
    Check(!PriorityQueueRemove(&queue, 999, 2), "Nonexistent fault rejected", failures);
    Check(!PriorityQueueRemove(&queue, 30, 1), "Wrong priority rejected", failures);
    Check(PriorityQueueSize(&queue) == 1, "One element remaining", failures);
    Check(PriorityQueueRemove(&queue, 30, 2), "Only remaining node removed", failures);
    Check(queue.levels[1].head == nullptr && queue.levels[1].tail == nullptr, "Head and tail are null", failures);
    Check(PriorityQueuePush(&queue, 50, 2), "Queue reusable after removal", failures);
    Check(PriorityQueueIsEmpty(&queue) == false, "Queue contains new element", failures);

    PriorityQueueDestroy(&queue);
}

// Test promene prioriteta.
static void TestChangePriority(int* failures)
{
    PriorityQueue queue = {};

    if (!Check(PriorityQueueInit(&queue, 3), "Queue initialized", failures))
        return;

    bool inserted =
        PriorityQueuePush(&queue, 1, 1) &&
        PriorityQueuePush(&queue, 2, 1) &&
        PriorityQueuePush(&queue, 3, 2);

    if (!Check(inserted, "Three faults added", failures))
    {
        PriorityQueueDestroy(&queue);
        return;
    }

    Check(PriorityQueueChangePriority(&queue, 1, 1, 3), "Fault escalated to priority 3", failures);
    Check(PriorityQueueSize(&queue) == 3, "Size unchanged after escalation", failures);
    Check(PriorityQueueChangePriority(&queue, 3, 2, 2), "Same priority accepted", failures);
    Check(!PriorityQueueChangePriority(&queue, 999, 1, 3), "Nonexistent fault rejected", failures);
    Check(!PriorityQueueChangePriority(&queue, 2, 1, 4), "Invalid new priority rejected", failures);

    uint32_t id = 0;
    uint32_t priority = 0;

    Check(PriorityQueuePop(&queue, &id, &priority) && id == 1 && priority == 3, "Escalated fault returned first", failures);
    Check(PriorityQueuePop(&queue, &id, &priority) && id == 3 && priority == 2, "Medium priority returned second", failures);
    Check(PriorityQueuePop(&queue, &id, &priority) && id == 2 && priority == 1, "Low priority returned last", failures);
    Check(PriorityQueueIsEmpty(&queue), "Queue empty after escalation test", failures);

    PriorityQueueDestroy(&queue);
}

// Proverava nezavisnost redova dva regiona.
static void TestRegions(int* failures)
{
    PriorityQueue region1 = {};
    PriorityQueue region2 = {};

    bool initialized =
        PriorityQueueInit(&region1, 3) &&
        PriorityQueueInit(&region2, 3);

    if (!Check(initialized, "Two regional queues initialized", failures))
    {
        PriorityQueueDestroy(&region1);
        PriorityQueueDestroy(&region2);
        return;
    }

    Check(PriorityQueuePush(&region1, 101, 2), "Fault added to region 1", failures);
    Check(PriorityQueuePush(&region2, 202, 3), "Fault added to region 2", failures);
    Check(PriorityQueueRemove(&region1, 101, 2), "Fault removed from region 1", failures);

    uint32_t id = 0;
    uint32_t priority = 0;

    Check(PriorityQueueIsEmpty(&region1), "Region 1 is empty", failures);
    Check(PriorityQueuePeek(&region2, &id, &priority) && id == 202 && priority == 3, "Region 2 remains unchanged", failures);

    PriorityQueueDestroy(&region1);
    PriorityQueueDestroy(&region2);
}

// Test sa 10000 elemenata.
static void TestLargeQueue(int* failures)
{
    PriorityQueue queue = {};
    const uint32_t count = 10000;

    if (!Check(PriorityQueueInit(&queue, 3), "Large queue initialized", failures))
        return;

    bool inserted = true;

    for (uint32_t i = 1; i <= count; i++)
    {
        uint32_t priority = (i - 1) % 3 + 1;

        if (!PriorityQueuePush(&queue, i, priority))
        {
            inserted = false;
            break;
        }
    }

    Check(inserted, "10000 elements inserted", failures);
    Check(PriorityQueueSize(&queue) == count, "Queue contains 10000 elements", failures);

    bool correctOrder = true;

    for (uint32_t p = 3; p > 0; p--)
    {
        for (uint32_t expectedId = p;
            expectedId <= count; expectedId += 3)
        {
            uint32_t id = 0;
            uint32_t priority = 0;

            if (!PriorityQueuePop(&queue, &id, &priority)
                || id != expectedId
                || priority != p)
            {
                correctOrder = false;
                break;
            }
        }

        if (!correctOrder)
        {
            break;
        }
    }

    Check(correctOrder, "10000 elements returned in correct order", failures);
    Check(PriorityQueueIsEmpty(&queue), "Large queue is empty", failures);

    PriorityQueueDestroy(&queue);
}

// Pokrece sve testove prioritetnog reda.
int RunPriorityQueueTests()
{
    int failures = 0;

    printf("\n=== PRIORITY QUEUE TESTS ===\n");

    printf("\n--- Initialization ---\n");
    TestInitialization(&failures);

    printf("\n--- Priority and FIFO ---\n");
    TestPriorityAndFIFO(&failures);

    printf("\n--- Remove ---\n");
    TestRemove(&failures);

    printf("\n--- Change priority ---\n");
    TestChangePriority(&failures);

    printf("\n--- Regional queues ---\n");
    TestRegions(&failures);

    printf("\n--- Large queue ---\n");
    TestLargeQueue(&failures);

    printf("\nFailed checks: %d\n", failures);

    if (failures == 0)
    {
        printf("ALL PRIORITY QUEUE TESTS PASSED!\n");
    }
    else
    {
        printf("PRIORITY QUEUE TESTS FAILED!\n");
    }

    return failures;
}