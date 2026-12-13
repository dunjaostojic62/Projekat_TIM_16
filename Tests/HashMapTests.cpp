#include "HashMapTests.h"
#include "HashMap.h"
#include <stdio.h>
#include <stdlib.h>

// Proverava rezultat pojedinacnog testa.
static void Check(bool condition, const char* name, int& failures)
{
    if (condition)
    {
        printf("[PASS] %s\n", name);
    }
    else
    {
        printf("[FAIL] %s\n", name);
        failures++;
    }
}

// Test inicijalizacije i osnovnih operacija.
static void TestBasicOperations(int& failures)
{
    printf("\n--- Basic operations ---\n");

    HashMap map = {};
    int value = 100;
    int duplicate = 200;

    Check(!HashMapInit(nullptr, 8),
        "Null map rejected", failures);

    Check(!HashMapInit(&map, 0),
        "Zero capacity rejected", failures);

    bool initialized = HashMapInit(&map, 8);

    Check(initialized,
        "Initialization", failures);

    if (!initialized)
    {
        return;
    }

    Check(map.capacity == 8, "Initial capacity", failures);
    Check(HashMapSize(&map) == 0, "Initially empty", failures);
    Check(!HashMapInit(&map, 8), "Double initialization rejected", failures);
    Check(!HashMapInsert(&map, 1, nullptr), "Null value rejected", failures);
    Check(HashMapInsert(&map, 1, &value), "Insert element", failures);
    Check(HashMapSize(&map) == 1, "Size after insert", failures);
    Check(HashMapFind(&map, 1) == &value, "Find existing element", failures);
    Check(HashMapFind(&map, 999) == nullptr, "Find missing element", failures);
    Check(!HashMapInsert(&map, 1, &duplicate), "Duplicate key rejected", failures);
    Check(HashMapFind(&map, 1) == &value, "Original value preserved", failures);
    Check(HashMapSize(&map) == 1, "Size unchanged after duplicate", failures);
    Check(HashMapRemove(&map, 999) == nullptr, "Remove missing element", failures);
    Check(HashMapRemove(&map, 1) == &value, "Remove existing element", failures);
    Check(HashMapFind(&map, 1) == nullptr, "Removed element not found", failures);
    Check(HashMapSize(&map) == 0, "Size after remove", failures);

    HashMapDestroy(&map);

    Check(map.buckets == nullptr && map.capacity == 0 && map.size == 0, "Destroy resets map", failures);

    HashMapDestroy(&map);
}

// Test kolizija i uklanjanja cvorova iz liste.
static void TestCollisions(int& failures)
{
    printf("\n--- Collisions ---\n");

    HashMap map = {};

    bool initialized = HashMapInit(&map, 8);

    Check(initialized,
        "Collision map initialization", failures);

    if (!initialized)
    {
        return;
    }

    int a = 90;
    int b = 170;
    int c = 250;
    int d = 330;

    Check(HashMapInsert(&map, 9, &a), "Insert key 9", failures);
    Check(HashMapInsert(&map, 17, &b), "Insert key 17", failures);
    Check(HashMapInsert(&map, 25, &c), "Insert key 25", failures);
    Check(HashMapInsert(&map, 33, &d), "Insert key 33", failures);
    Check(HashMapFind(&map, 9) == &a &&
        HashMapFind(&map, 17) == &b &&
        HashMapFind(&map, 25) == &c &&
        HashMapFind(&map, 33) == &d,
        "All colliding elements found", failures);

    Check(HashMapRemove(&map, 25) == &c, "Remove middle node", failures);
    Check(HashMapRemove(&map, 9) == &a, "Remove last node", failures);
    Check(HashMapRemove(&map, 33) == &d, "Remove first node", failures);
    Check(HashMapFind(&map, 17) == &b, "Remaining element preserved", failures);
    Check(HashMapFind(&map, 25) == nullptr &&
        HashMapFind(&map, 9) == nullptr &&
        HashMapFind(&map, 33) == nullptr,
        "Removed keys not found", failures);
    Check(HashMapSize(&map) == 1, "Size after collision removals", failures);
    Check(HashMapRemove(&map, 17) == &b, "Remove only remaining node", failures);
    Check(HashMapSize(&map) == 0, "Collision map empty", failures);

    HashMapDestroy(&map);
}

// Test prosirivanja hash tabele.
static void TestRehash(int& failures)
{
    printf("\n--- Rehash ---\n");

    HashMap map = {};

    bool initialized = HashMapInit(&map, 4);

    Check(initialized,
        "Rehash map initialization", failures);

    if (!initialized)
    {
        return;
    }

    int values[4] = { 10, 50, 130, 90 };

    Check(HashMapInsert(&map, 1, &values[0]),
        "Insert key 1", failures);

    Check(HashMapInsert(&map, 5, &values[1]),
        "Insert key 5", failures);

    Check(HashMapInsert(&map, 13, &values[2]),
        "Insert key 13", failures);

    Check(map.capacity == 4,
        "Capacity before rehash", failures);

    Check(HashMapInsert(&map, 9, &values[3]),
        "Insert element triggering rehash", failures);

    Check(map.capacity == 8,
        "Capacity doubled", failures);

    Check(HashMapSize(&map) == 4,
        "Size preserved after rehash", failures);

    Check(HashMapFind(&map, 1) == &values[0] &&
        HashMapFind(&map, 5) == &values[1] &&
        HashMapFind(&map, 13) == &values[2] &&
        HashMapFind(&map, 9) == &values[3],
        "All elements preserved after rehash",
        failures);

    HashMapDestroy(&map);
}

// Test rada sa 10000 elemenata.
static void TestLargeMap(int& failures)
{
    printf("\n--- Large map ---\n");

    const uint32_t COUNT = 10000;

    HashMap map = {};

    bool initialized = HashMapInit(&map, 16);

    Check(initialized, "Large map initialization", failures);

    if (!initialized)
    {
        return;
    }

    int* values = (int*)malloc(COUNT * sizeof(int));

    Check(values != nullptr, "Allocate test values", failures);

    if (values == nullptr)
    {
        HashMapDestroy(&map);
        return;
    }

    bool allInserted = true;

    for (uint32_t i = 0; i < COUNT; i++)
    {
        values[i] = (int)(i * 10);

        if (!HashMapInsert(&map, i + 1, &values[i]))
        {
            allInserted = false;
            break;
        }
    }

    Check(allInserted,
        "Insert 10000 elements", failures);

    Check(HashMapSize(&map) == COUNT,
        "Size equals 10000", failures);

    bool allFound = true;

    for (uint32_t i = 0; i < COUNT; i++)
    {
        if (HashMapFind(&map, i + 1) != &values[i])
        {
            allFound = false;
            break;
        }
    }

    Check(allFound, "Find all 10000 elements", failures);
    printf("Final capacity: %zu\n", map.capacity);
    Check(map.capacity == 16384, "Expected final capacity", failures);

    bool allRemoved = true;

    for (uint32_t i = 0; i < COUNT; i += 2)
    {
        if (HashMapRemove(&map, i + 1) != &values[i])
        {
            allRemoved = false;
            break;
        }
    }

    Check(allRemoved, "Remove 5000 elements", failures);
    Check(HashMapSize(&map) == 5000, "Size after 5000 removals", failures);

    bool correctRemaining = true;

    for (uint32_t i = 0; i < COUNT; i++)
    {
        void* result = HashMapFind(&map, i + 1);

        if (i % 2 == 0)
        {
            if (result != nullptr)
            {
                correctRemaining = false;
                break;
            }
        }
        else if (result != &values[i])
        {
            correctRemaining = false;
            break;
        }
    }

    Check(correctRemaining, "Remaining elements are correct", failures);

    HashMapDestroy(&map);

    Check(map.buckets == nullptr && map.size == 0 && map.capacity == 0, "Large map destroyed", failures);

    // Hash mapa ne oslobadja podatke na koje value pokazuje.
    free(values);
}

// Pokrece sve testove hash mape.
int RunHashMapTests()
{
    int failures = 0;

    printf("=== HASH MAP TESTS ===\n");

    TestBasicOperations(failures);
    TestCollisions(failures);
    TestRehash(failures);
    TestLargeMap(failures);

    printf("\n=== TEST RESULTS ===\n");
    printf("Failed checks: %d\n", failures);

    if (failures == 0)
    {
        printf("ALL HASH MAP TESTS PASSED!\n");
    }

    return failures;
}
