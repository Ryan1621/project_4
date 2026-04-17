#ifndef PROCESSING_H
#define PROCESSING_H
/*
 * Name: Xinyue Chang and Ran Huo
 * Date: April 17, 2026
 * Assignment Title: CS 15 Project 4: gerp
 * Purpose:
 *     This file declares helper functions for string processing in
 *     gerp, including stripping non-alphanumeric characters,
 *     lowercasing, tokenizing, and simple prefix handling.
 */

#include <string>
#include <vector>

using namespace std;

/*
 * name: stripNonAlphaNum
 * purpose:
 *     Remove all leading and trailing non-alphanumeric characters
 *     from the given string.
 * arguments:
 *     input - the string to process
 * returns:
 *     the processed string
 */
string stripNonAlphaNum(string input);

/*
 * name: toLowerCase
 * purpose:
 *     Convert every alphabetic character in the given string to
 *     lowercase.
 * arguments:
 *     input - the string to convert
 * returns:
 *     lowercase version of input
 */
string toLowerCase(const string &input);

/*
 * name: splitIntoTokens
 * purpose:
 *     Split a line on whitespace into raw tokens.
 * arguments:
 *     line - the input line
 * returns:
 *     a vector containing the whitespace-separated tokens
 */
vector<string> splitIntoTokens(const string &line);

/*
 * name: startsWith
 * purpose:
 *     Determine whether a string begins with a given prefix.
 * arguments:
 *     text   - the full string
 *     prefix - the prefix to test
 * returns:
 *     true if text begins with prefix, false otherwise
 */
bool startsWith(const string &text, const string &prefix);

/*
 * name: removePrefix
 * purpose:
 *     Remove a known prefix from the beginning of a string.
 * arguments:
 *     text   - the full string
 *     prefix - the prefix to remove
 * returns:
 *     the remaining part of the string after the prefix
 */
string removePrefix(const string &text, const string &prefix);

/*
 * name: trimLeadingSpaces
 * purpose:
 *     Remove leading whitespace characters from a string.
 * arguments:
 *     text - the string to trim
 * returns:
 *     the trimmed string
 */
string trimLeadingSpaces(const string &text);

#endif