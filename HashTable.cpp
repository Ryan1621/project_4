/*
 * Name: Xinyue Chang and Ran Huo
 * Date: April 17, 2026
 * Assignment Title: CS 15 Project 4: gerp
 * Purpose:
 *     This file implements a dynamically resizing hash table for the
 *     gerp search engine. The table maps lowercase processed words to
 *     entries containing all exact case-sensitive variants and the
 *     line IDs where those variants appear.
 */

#include "HashTable.h"
#include "processing.h"

#include <functional>

using namespace std;

/*
 * name: HashTable
 * purpose:
 *     Construct a hash table with a default number of buckets and
 *     a default load factor threshold.
 * arguments:
 *     initialBucketCount - initial number of buckets
 * returns:
 *     none
 */
HashTable::HashTable(int initialBucketCount)
{
    if (initialBucketCount < 1) {
        initialBucketCount = 1009;
    }

    buckets.resize(initialBucketCount);
    entryCount = 0;
    maxLoadFactor = 0.7;
}

/*
 * name: ~HashTable
 * purpose:
 *     Destroy the hash table.
 * arguments:
 *     none
 * returns:
 *     none
 */
HashTable::~HashTable()
{
    /* vector and list clean themselves up */
}

/*
 * name: insert
 * purpose:
 *     Insert one processed word occurrence into the index.
 *     The word is stored under its lowercase key, while preserving
 *     the exact original casing in a WordVariant.
 * arguments:
 *     originalWord - processed word with exact original casing
 *     lineId       - line ID where the word appears
 * returns:
 *     none
 */
void HashTable::insert(const string &originalWord, int lineId)
{
    string lowerKey = toLowerCase(originalWord);
    int bucketIndex = getBucketIndex(lowerKey);

    for (list<WordEntry>::iterator it = buckets[bucketIndex].begin();
         it != buckets[bucketIndex].end(); ++it) {

        if (it->lowerKey == lowerKey) {
            WordVariant *variant = findVariant(*it, originalWord);

            if (variant == nullptr) {
                WordVariant newVariant;
                newVariant.originalWord = originalWord;
                newVariant.lineIds.push_back(lineId);
                it->variants.push_back(newVariant);
            } else {
                if (variant->lineIds.empty() or
                    variant->lineIds.back() != lineId) {
                    variant->lineIds.push_back(lineId);
                }
            }
            return;
        }
    }

    WordEntry newEntry;
    newEntry.lowerKey = lowerKey;

    WordVariant firstVariant;
    firstVariant.originalWord = originalWord;
    firstVariant.lineIds.push_back(lineId);

    newEntry.variants.push_back(firstVariant);
    buckets[bucketIndex].push_back(newEntry);
    entryCount++;

    if (shouldRehash()) {
        rehash();
    }
}

/*
 * name: findEntry
 * purpose:
 *     Find the entry for a given lowercase key.
 * arguments:
 *     lowerKey - lowercase processed word
 * returns:
 *     pointer to the matching WordEntry if found, nullptr otherwise
 */
WordEntry *HashTable::findEntry(const string &lowerKey)
{
    int bucketIndex = getBucketIndex(lowerKey);

    for (list<WordEntry>::iterator it = buckets[bucketIndex].begin();
         it != buckets[bucketIndex].end(); ++it) {

        if (it->lowerKey == lowerKey) {
            return &(*it);
        }
    }

    return nullptr;
}

/*
 * name: getEntryCount
 * purpose:
 *     Return the number of distinct lowercase keys stored.
 * arguments:
 *     none
 * returns:
 *     number of entries
 */
int HashTable::getEntryCount() const
{
    return entryCount;
}

/*
 * name: getBucketCount
 * purpose:
 *     Return the number of buckets currently in the table.
 * arguments:
 *     none
 * returns:
 *     number of buckets
 */
int HashTable::getBucketCount() const
{
    return buckets.size();
}

/*
 * name: getLoadFactor
 * purpose:
 *     Return the current load factor of the table.
 * arguments:
 *     none
 * returns:
 *     current load factor
 */
double HashTable::getLoadFactor() const
{
    if (buckets.empty()) {
        return 0.0;
    }

    return (double)entryCount / buckets.size();
}

/*
 * name: getBucketIndex
 * purpose:
 *     Compute the bucket index for a lowercase key.
 * arguments:
 *     lowerKey - lowercase processed word
 * returns:
 *     valid bucket index
 */
int HashTable::getBucketIndex(const string &lowerKey) const
{
    size_t hashValue = hash<string>{}(lowerKey);
    return hashValue % buckets.size();
}

/*
 * name: shouldRehash
 * purpose:
 *     Determine whether the table should expand based on load factor.
 * arguments:
 *     none
 * returns:
 *     true if rehashing is needed, false otherwise
 */
bool HashTable::shouldRehash() const
{
    return getLoadFactor() > maxLoadFactor;
}

/*
 * name: rehash
 * purpose:
 *     Expand the table and reinsert all existing entries into the
 *     new bucket array.
 * arguments:
 *     none
 * returns:
 *     none
 */
void HashTable::rehash()
{
    int newBucketCount = buckets.size() * 2 + 1;
    vector< list<WordEntry> > oldBuckets = buckets;

    buckets.clear();
    buckets.resize(newBucketCount);

    for (int i = 0; i < (int)oldBuckets.size(); i++) {
        for (list<WordEntry>::iterator it = oldBuckets[i].begin();
             it != oldBuckets[i].end(); ++it) {

            int newIndex = getBucketIndex(it->lowerKey);
            buckets[newIndex].push_back(*it);
        }
    }
}

/*
 * name: findVariant
 * purpose:
 *     Find an exact case-sensitive word variant inside an entry.
 * arguments:
 *     entry        - entry to search
 *     originalWord - exact processed word
 * returns:
 *     pointer to matching WordVariant if found, nullptr otherwise
 */
WordVariant *HashTable::findVariant(WordEntry &entry,
                                    const string &originalWord)
{
    for (int i = 0; i < (int)entry.variants.size(); i++) {
        if (entry.variants[i].originalWord == originalWord) {
            return &entry.variants[i];
        }
    }

    return nullptr;
}