#ifndef GERP_H
#define GERP_H
/*
 * Name: Xinyue Chang and Ran Huo
 * Date: April 17, 2026
 * Assignment Title: CS 15 Project 4: gerp
 * Purpose:
 *     This file declares the Gerp class, which manages indexing files,
 *     storing line information, processing user queries, and printing
 *     search results in the format required by the project spec.
 */

#include "HashTable.h"
#include "IndexTypes.h"

#include <string>
#include <vector>
#include <fstream>

using namespace std;

class DirNode;

class Gerp {
public:
    /*
     * name: Gerp
     * purpose:
     *     Construct an empty gerp search engine.
     * arguments:
     *     none
     * returns:
     *     none
     */
    Gerp();

    /*
     * name: ~Gerp
     * purpose:
     *     Destroy the gerp object.
     * arguments:
     *     none
     * returns:
     *     none
     */
    ~Gerp();

    /*
     * name: buildIndex
     * purpose:
     *     Traverse the given root directory and build the line table
     *     and word index for all files in the tree.
     * arguments:
     *     rootDirectory - directory to index
     * returns:
     *     none
     */
    void buildIndex(const string &rootDirectory);

    /*
     * name: queryLoop
     * purpose:
     *     Run the interactive query loop and write query results to the
     *     current output file.
     * arguments:
     *     outputFileName - initial output file name
     * returns:
     *     none
     */
    void queryLoop(const string &outputFileName);

private:
    HashTable index;
    vector<string> filePaths;
    vector<LineRecord> lines;

    /*
     * name: traverseAndIndex
     * purpose:
     *     Recursively traverse the FSTree and index each file found.
     * arguments:
     *     node - current directory node
     *     path - full path of the current directory
     * returns:
     *     none
     */
    void traverseAndIndex(DirNode *node, const string &path);

    /*
     * name: indexFile
     * purpose:
     *     Read one file line by line, store line records, and index
     *     the words on each line.
     * arguments:
     *     filePath - full path to the file
     * returns:
     *     none
     */
    void indexFile(const string &filePath);

    /*
     * name: indexLine
     * purpose:
     *     Process one line of text, extract valid processed words,
     *     remove same-line duplicates of the same exact variant, and
     *     insert them into the index.
     * arguments:
     *     line   - line text
     *     lineId - line ID of this line in the line table
     * returns:
     *     none
     */
    void indexLine(const string &line, int lineId);

    /*
     * name: processCommand
     * purpose:
     *     Process one full command-line input from the user.
     * arguments:
     *     commandLine - one line read from std::cin
     *     outFile     - currently open output stream
     * returns:
     *     false if program should quit, true otherwise
     */
    bool processCommand(const string &commandLine, ofstream &outFile);

    /*
     * name: processDefaultQueries
     * purpose:
     *     Process one or more normal case-sensitive queries from a line.
     * arguments:
     *     queryLine - input line containing one or more raw words
     *     outFile   - output stream
     * returns:
     *     none
     */
    void processDefaultQueries(const string &queryLine, ofstream &outFile);

    /*
     * name: processInsensitiveQueries
     * purpose:
     *     Process one or more case-insensitive queries from a line.
     * arguments:
     *     queryLine - input line after removing the command prefix
     *     outFile   - output stream
     * returns:
     *     none
     */
    void processInsensitiveQueries(const string &queryLine, ofstream &outFile);

    /*
     * name: runCaseSensitiveQuery
     * purpose:
     *     Execute one exact case-sensitive query token.
     * arguments:
     *     query   - one raw query token
     *     outFile - output stream
     * returns:
     *     none
     */
    void runCaseSensitiveQuery(const string &query, ofstream &outFile);

    /*
     * name: runCaseInsensitiveQuery
     * purpose:
     *     Execute one case-insensitive query token.
     * arguments:
     *     query   - one raw query token
     *     outFile - output stream
     * returns:
     *     none
     */
    void runCaseInsensitiveQuery(const string &query, ofstream &outFile);

    /*
     * name: printLineById
     * purpose:
     *     Print one matched line in the required format:
     *     FileNameWithPath:LineNum: Line
     * arguments:
     *     lineId  - ID of the stored line
     *     outFile - output stream
     * returns:
     *     none
     */
    void printLineById(int lineId, ofstream &outFile) const;

    /*
     * name: addFilePath
     * purpose:
     *     Store one file path and return its file ID.
     * arguments:
     *     filePath - full path to a file
     * returns:
     *     file ID assigned to that path
     */
    int addFilePath(const string &filePath);

    /*
     * name: addLineRecord
     * purpose:
     *     Store one line and return its line ID.
     * arguments:
     *     fileId     - file ID of the file containing the line
     *     lineNumber - line number within the file
     *     text       - line text
     * returns:
     *     line ID assigned to the stored line
     */
    int addLineRecord(int fileId, int lineNumber, const string &text);
};

#endif