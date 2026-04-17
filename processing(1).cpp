/*
 * Name: Xinyue Chang and Ran Huo
 * Date: April 17, 2026
 * Assignment Title: CS 15 Project 4: gerp
 * Purpose:
 *     This file implements helper functions for string processing in
 *     gerp. These functions support stripping leading and trailing
 *     non-alphanumeric characters, converting strings to lowercase,
 *     splitting lines into tokens, and handling command prefixes.
 */

#include "processing.h"

#include <cctype>
#include <sstream>

using namespace std;

/*
 * name: stripNonAlphaNum
 * purpose:
 *     Remove all leading and trailing non-alphanumeric characters
 *     from the given string.
 * arguments:
 *     input - the string to process
 * returns:
 *     the processed string with leading and trailing non-alphanumeric
 *     characters removed
 */
string stripNonAlphaNum(string input)
{
    int start = 0;
    int end = input.length() - 1;

    while (start < (int)input.length() and
           not isalnum((unsigned char)input[start])) {
        start++;
    }

    while (end >= start and
           not isalnum((unsigned char)input[end])) {
        end--;
    }

    if (start > end) {
        return "";
    }

    return input.substr(start, end - start + 1);
}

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
string toLowerCase(const string &input)
{
    string result = input;

    for (int i = 0; i < (int)result.length(); i++) {
        result[i] = tolower((unsigned char)result[i]);
    }

    return result;
}

/*
 * name: splitIntoTokens
 * purpose:
 *     Split a line on whitespace into raw tokens.
 * arguments:
 *     line - the input line
 * returns:
 *     a vector containing the whitespace-separated tokens
 */
vector<string> splitIntoTokens(const string &line)
{
    vector<string> tokens;
    istringstream input(line);
    string token;

    while (input >> token) {
        tokens.push_back(token);
    }

    return tokens;
}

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
bool startsWith(const string &text, const string &prefix)
{
    if (prefix.length() > text.length()) {
        return false;
    }

    for (int i = 0; i < (int)prefix.length(); i++) {
        if (text[i] != prefix[i]) {
            return false;
        }
    }

    return true;
}

/*
 * name: removePrefix
 * purpose:
 *     Remove a known prefix from the beginning of a string.
 * arguments:
 *     text   - the full string
 *     prefix - the prefix to remove
 * returns:
 *     the remaining part of the string after the prefix
 *       Note: If text does not begin with prefix, the original text is
 *             returned unchanged.
 */
string removePrefix(const string &text, const string &prefix)
{
    if (not startsWith(text, prefix)) {
        return text;
    }

    return text.substr(prefix.length());
}

/*
 * name: trimLeadingSpaces
 * purpose:
 *     Remove leading whitespace characters from a string.
 * arguments:
 *     text - the string to trim
 * returns:
 *     the trimmed string
 */
string trimLeadingSpaces(const string &text)
{
    int start = 0;

    while (start < (int)text.length() and
           isspace((unsigned char)text[start])) {
        start++;
    }

    return text.substr(start);
}