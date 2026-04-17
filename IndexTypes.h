#ifndef INDEX_TYPES_H
#define INDEX_TYPES_H
/*
 * Name: Xinyue Chang and Ran Huo
 * Date: April 17, 2026
 * Assignment Title: CS 15 Project 4: gerp
 * Purpose:
 *     This file defines the core data structures shared by the gerp
 *     indexing system. These structs represent stored lines of text,
 *     exact case-sensitive word variants, and lowercase-key entries
 *     in the main search index.
 */

#include <string>
#include <vector>

using namespace std;

/*
 * struct LineRecord
 *    Purpose: Store one line from an indexed file.
 *       Note: Each line is stored exactly once and later referenced
 *             by its line ID (its index in the line table).
 */
struct LineRecord {
    int fileId;
    int lineNumber;
    string text;
};

/*
 * struct WordVariant
 *    Purpose: Store one exact case-sensitive form of a word and the
 *             line IDs where that exact form appears.
 * Example:
 *     originalWord = "We"
 *     lineIds = {2, 8, 17}
 */
struct WordVariant {
    string originalWord;
    vector<int> lineIds;
};

/*
 * struct WordEntry
 *    Purpose: Store all case-sensitive variants that share the same
 *             lowercase processed form.
 * Example:
 *     lowerKey = "we"
 *     variants may include "we", "We", and "WE"
 */
struct WordEntry {
    string lowerKey;
    vector<WordVariant> variants;
};

#endif