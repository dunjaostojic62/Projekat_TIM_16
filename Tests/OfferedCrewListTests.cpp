#include "OfferedCrewListTests.h"
#include "OfferedCrewList.h"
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

static void TestBasicOperations(int* failures)
{
    printf("\n--- Basic operations ---\n");

    OfferedCrewList list = {};

    Check(OfferedCrewListIsEmpty(&list), "List is initially empty", failures);
    Check(OfferedCrewListSize(&list) == 0, "Initial size is zero", failures);
    Check(!OfferedCrewListAdd(nullptr, 1), "Null list rejected", failures);
    Check(!OfferedCrewListAdd(&list, 0), "Crew ID 0 rejected", failures);
    Check(OfferedCrewListAdd(&list, 10), "Crew 10 added", failures);
    Check(OfferedCrewListAdd(&list, 20), "Crew 20 added", failures);
    Check(OfferedCrewListSize(&list) == 2, "Size after insertion", failures);
    Check(OfferedCrewListContains(&list, 10), "Existing crew found", failures);
    Check(!OfferedCrewListContains(&list, 99), "Nonexistent crew not found", failures);
    Check(!OfferedCrewListAdd(&list, 10), "Duplicate crew rejected", failures);
    Check(OfferedCrewListSize(&list) == 2, "Size unchanged after duplicate", failures);

    OfferedCrewListClear(&list);
    Check(OfferedCrewListIsEmpty(&list), "List cleared", failures);
}

static void TestRemove(int* failures)
{
    printf("\n--- Remove ---\n");

    OfferedCrewList list = {};
    OfferedCrewListAdd(&list, 10);
    OfferedCrewListAdd(&list, 20);
    OfferedCrewListAdd(&list, 30);
    OfferedCrewListAdd(&list, 40);

    Check(OfferedCrewListSize(&list) == 4, "Four crews added", failures);
    Check(OfferedCrewListRemove(&list, 30), "Middle node removed", failures);
    Check(!OfferedCrewListContains(&list, 30), "Removed crew not found", failures);
    Check(OfferedCrewListRemove(&list, 40), "First node removed", failures);
    Check(OfferedCrewListRemove(&list, 10), "Last node removed", failures);
    Check(!OfferedCrewListRemove(&list, 99), "Nonexistent crew rejected", failures);
    Check(OfferedCrewListSize(&list) == 1, "One crew remaining", failures);
    Check(OfferedCrewListRemove(&list, 20), "Only remaining node removed", failures);
    Check(list.head == nullptr, "Head is null", failures);
    Check(OfferedCrewListIsEmpty(&list), "List is empty", failures);

    OfferedCrewListClear(&list);
}

static void TestIndependentLists(int* failures)
{
    printf("\n--- Independent lists ---\n");

    OfferedCrewList fault1 = {};
    OfferedCrewList fault2 = {};

    Check(OfferedCrewListAdd(&fault1, 10), "Crew 10 offered fault 1", failures);
    Check(OfferedCrewListAdd(&fault2, 10), "Crew 10 offered fault 2", failures);
    Check(OfferedCrewListRemove(&fault1, 10), "Crew removed from fault 1", failures);
    Check(OfferedCrewListIsEmpty(&fault1), "Fault 1 list is empty", failures);
    Check(OfferedCrewListContains(&fault2, 10), "Fault 2 list remains unchanged", failures);

    OfferedCrewListClear(&fault1);
    OfferedCrewListClear(&fault2);
}

static void TestLargeList(int* failures)
{
    printf("\n--- Large list ---\n");

    OfferedCrewList list = {};

    bool allAdded = true;

    for (uint32_t i = 1; i <= 100; i++)
    {
        if (!OfferedCrewListAdd(&list, i))
        {
            allAdded = false;
        }
    }

    Check(allAdded, "100 crews added", failures);
    Check(OfferedCrewListSize(&list) == 100, "List contains 100 crews", failures);

    bool allFound = true;

    for (uint32_t i = 1; i <= 100; i++)
    {
        if (!OfferedCrewListContains(&list, i))
        {
            allFound = false;
        }
    }

    Check(allFound, "All 100 crews found", failures);

    bool allRemoved = true;

    for (uint32_t i = 2; i <= 100; i += 2)
    {
        if (!OfferedCrewListRemove(&list, i))
        {
            allRemoved = false;
        }
    }

    Check(allRemoved, "50 crews removed", failures);
    Check(OfferedCrewListSize(&list) == 50, "50 crews remaining", failures);

    bool correctElements = true;

    for (uint32_t i = 1; i <= 100; i++)
    {
        bool expected = (i % 2 != 0);

        if (OfferedCrewListContains(&list, i) != expected)
        {
            correctElements = false;
        }
    }

    Check(correctElements, "Remaining crews are correct", failures);
    OfferedCrewListClear(&list);
    Check(OfferedCrewListIsEmpty(&list), "Large list cleared", failures);
}

static void TestReuse(int* failures)
{
    printf("\n--- List reuse ---\n");

    OfferedCrewList list = {};

    OfferedCrewListAdd(&list, 1);
    OfferedCrewListAdd(&list, 2);

    OfferedCrewListClear(&list);
    OfferedCrewListClear(&list);

    Check(list.head == nullptr, "Repeated clear is safe", failures);
    Check(OfferedCrewListSize(&list) == 0, "Size reset to zero", failures);
    Check(OfferedCrewListAdd(&list, 100), "List reusable after clearing", failures);
    Check(OfferedCrewListContains(&list, 100), "New crew found", failures);

    OfferedCrewListClear(&list);
}

int RunOfferedCrewListTests()
{
    int failures = 0;

    printf("\n=== OFFERED CREW LIST TESTS ===\n");

    TestBasicOperations(&failures);
    TestRemove(&failures);
    TestIndependentLists(&failures);
    TestLargeList(&failures);
    TestReuse(&failures);

    printf("\nFailed checks: %d\n", failures);

    if (failures == 0)
    {
        printf("ALL OFFERED CREW LIST TESTS PASSED!\n");
    }
    else
    {
        printf("OFFERED CREW LIST TESTS FAILED!\n");
    }

    return failures;
}