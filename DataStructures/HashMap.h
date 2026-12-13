#pragma once

#include <stdint.h>
#include <stddef.h>

struct HashNode
{
    uint32_t key;
    void* value;
    HashNode* next;
};

struct HashMap
{
    HashNode** buckets;
    size_t capacity;
    size_t size;
};

// Inicijalizuje praznu hash mapu.
bool HashMapInit(HashMap* map, size_t capacity);

// Dodaje element ako kljuc vec ne postoji.
bool HashMapInsert(HashMap* map, uint32_t key, void* value);

// Pronalazi vrednost za zadati kljuc.
// Vraca nullptr ako kljuc ne postoji.
void* HashMapFind(const HashMap* map, uint32_t key);

// Uklanja element i vraca njegovu vrednost.
void* HashMapRemove(HashMap* map, uint32_t key);

// Vraca broj elemenata u mapi.
size_t HashMapSize(const HashMap* map);

// Oslobadja cvorove i tabelu.
// Ne oslobadja podatke na koje value pokazuje.
void HashMapDestroy(HashMap* map);
