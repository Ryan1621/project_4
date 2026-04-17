#ifndef HASH_TABLE_H
#define HASH_TABLE_H
/*
 * Name: Xinyue Chang and Ran Huo
 * Date: April 17, 2026
 * Assignment Title: CS 15 Project 4: gerp
 * Purpose:
 *     This file declares a dynamically resizing hash table used by
 *     gerp to index processed words. The table maps a lowercase key
 *     to a WordEntry that stores all case-sensitive variants and the
 *     line IDs where each variant appears.
 */

#include "IndexTypes.h"

#include <string>
#include <vector>
#include <list>

using namespace std;

class HashTable {
public:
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
    HashTable(int initialBucketCount = 1009);

    /*
     * name: ~HashTable
     * purpose:
     *     Destroy the hash table.
     * arguments:
     *     none
     * returns:
     *     none
     */
    ~HashTable();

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
    void insert(const string &originalWord, int lineId);

    /*
     * name: findEntry
     * purpose:
     *     Find the entry for a given lowercase key.
     * arguments:
     *     lowerKey - lowercase processed word
     * returns:
     *     pointer to the matching WordEntry if found, nullptr otherwise
     */
    WordEntry *findEntry(const string &lowerKey);

    /*
     * name: getEntryCount
     * purpose:
     *     Return the number of distinct lowercase keys stored.
     * arguments:
     *     none
     * returns:
     *     number of entries
     */
    int getEntryCount() const;

    /*
     * name: getBucketCount
     * purpose:
     *     Return the number of buckets currently in the table.
     * arguments:
     *     none
     * returns:
     *     number of buckets
     */
    int getBucketCount() const;

    /*
     * name: getLoadFactor
     * purpose:
     *     Return the current load factor of the table.
     * arguments:
     *     none
     * returns:
     *     current load factor
     */
    double getLoadFactor() const;

private:
    vector< list<WordEntry> > buckets;
    int entryCount;
    double maxLoadFactor;

    /*
     * name: getBucketIndex
     * purpose:
     *     Compute the bucket index for a lowercase key.
     * arguments:
     *     lowerKey - lowercase processed word
     * returns:
     *     valid bucket index
     */
    int getBucketIndex(const string &lowerKey) const;

    /*
     * name: shouldRehash
     * purpose:
     *     Determine whether the table should expand based on load
     *     factor.
     * arguments:
     *     none
     * returns:
     *     true if rehashing is needed, false otherwise
     */
    bool shouldRehash() const;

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
    void rehash();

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
    WordVariant *findVariant(WordEntry &entry, const string &originalWord);
};

#endif