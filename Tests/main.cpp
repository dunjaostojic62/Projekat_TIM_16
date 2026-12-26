#include "HashMapTests.h"
#include "PriorityQueueTests.h"
#include "OfferedCrewListTests.h"
#include "MinHeapTests.h"
#include <stdio.h>

#ifdef _DEBUG
#include <crtdbg.h>
#endif

int main()
{
#ifdef _DEBUG
    _CrtSetDbgFlag(
        _CrtSetDbgFlag(_CRTDBG_REPORT_FLAG)
        | _CRTDBG_ALLOC_MEM_DF);

    _CrtSetReportMode(_CRT_WARN, _CRTDBG_MODE_DEBUG);
#endif

    int failures = RunHashMapTests();
    failures += RunPriorityQueueTests();
    failures += RunOfferedCrewListTests();
    failures += RunMinHeapTests();

#ifdef _DEBUG
    printf("\n=== MEMORY LEAK CHECK ===\n");

    if (_CrtDumpMemoryLeaks())
    {
        printf("[FAIL] Memory leaks detected!\n");
        failures++;
    }
    else
    {
        printf("[PASS] No memory leaks detected!\n");
    }
#endif

    printf("\nTotal failed checks: %d\n", failures);

    return failures;
}
