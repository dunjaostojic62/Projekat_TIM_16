#include "HashMap.h"
#include <stdlib.h>

// racunanje indeksa.
static size_t HashIndex(uint32_t key, size_t capacity)
{
    return key % capacity;
}

// Prosiruje tabelu i prerasporedjuje postojece cvorove.
static bool HashMapRehash(HashMap* map)
{
    if (map->capacity > SIZE_MAX / 2 / sizeof(HashNode*))
    {
        return false;
    }

    size_t newCapacity = map->capacity * 2;

    HashNode** newBuckets = (HashNode**)calloc(newCapacity, sizeof(HashNode*));

    if (newBuckets == nullptr)
    {
        return false;
    }

    for (size_t i = 0; i < map->capacity; i++)
    {
        HashNode* current = map->buckets[i];

        while (current != nullptr)
        {
            HashNode* next = current->next;

            size_t newIndex = HashIndex(current->key, newCapacity);
            current->next = newBuckets[newIndex];
            newBuckets[newIndex] = current;
            current = next;
        }
    }

    free(map->buckets);

    map->buckets = newBuckets;
    map->capacity = newCapacity;

    return true;
}

// Inicijalizuje praznu hash mapu.
bool HashMapInit(HashMap* map, size_t capacity)
{
    if (map == nullptr || capacity == 0)
    {
        return false;
    }
    if (map->buckets != nullptr ||
        capacity > SIZE_MAX / sizeof(HashNode*))
    {
        return false;
    }
    map->buckets = (HashNode**)calloc(capacity, sizeof(HashNode*));

    if (map->buckets == nullptr)
    {
        return false;
    }
    map->capacity = capacity;
    map->size = 0;

    return true;
}

// Pronalazi vrednost na osnovu kljuca.
void* HashMapFind(const HashMap* map, uint32_t key)
{
    if (map == nullptr || map->buckets == nullptr)
    {
        return nullptr;
    }

    size_t index = HashIndex(key, map->capacity);
    HashNode* current = map->buckets[index];

    while (current != nullptr)
    {
        if (current->key == key)
        {
            return current->value;
        }

        current = current->next;
    }

    return nullptr;
}

// Dodaje novi element u hash mapu.
bool HashMapInsert(HashMap* map, uint32_t key, void* value)
{
    if (map == nullptr || map->buckets == nullptr || value == nullptr)
    {
        return false;
    }

    if (HashMapFind(map, key) != nullptr)
    {
        return false;
    }

    HashNode* newNode = (HashNode*)malloc(sizeof(HashNode));

    if (newNode == nullptr)
    {
        return false;
    }

    size_t threshold = (map->capacity / 4) * 3 + ((map->capacity % 4) * 3) / 4;

    if (map->size >= threshold)
    {
        if (!HashMapRehash(map))
        {
            free(newNode);
            return false;
        }
    }

    size_t index = HashIndex(key, map->capacity);
    newNode->key = key;
    newNode->value = value;
    newNode->next = map->buckets[index];
    map->buckets[index] = newNode;
    map->size++;

    return true;
}

// Uklanja element i vraca njegovu vrednost.
void* HashMapRemove(HashMap* map, uint32_t key)
{
    if (map == nullptr || map->buckets == nullptr)
    {
        return nullptr;
    }

    size_t index = HashIndex(key, map->capacity);

    HashNode* current = map->buckets[index];
    HashNode* previous = nullptr;

    while (current != nullptr)
    {
        if (current->key == key)
        {
            if (previous == nullptr)
            {
                map->buckets[index] = current->next;
            }
            else
            {
                previous->next = current->next;
            }

            void* value = current->value;

            free(current);
            map->size--;

            return value;
        }

        previous = current;
        current = current->next;
    }

    return nullptr;
}

// Vraca broj elemenata u hash mapi.
size_t HashMapSize(const HashMap* map)
{
    if (map == nullptr)
    {
        return 0;
    }
    return map->size;
}

// Oslobadja memoriju hash mape.
void HashMapDestroy(HashMap* map)
{
    if (map == nullptr || map->buckets == nullptr)
    {
        return;
    }

    for (size_t i = 0; i < map->capacity; i++)
    {
        HashNode* current = map->buckets[i];

        while (current != nullptr)
        {
            HashNode* next = current->next;

            free(current);

            current = next;
        }
    }

    free(map->buckets);

    map->buckets = nullptr;
    map->capacity = 0;
    map->size = 0;
}
