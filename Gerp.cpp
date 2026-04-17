/*
 * Name: Xinyue Chang and Ran Huo
 * Date: April 17, 2026
 * Assignment Title: CS 15 Project 4: gerp
 * Purpose:
 *     This file implements the Gerp class. It builds an index over all
 *     files in a directory tree, stores line information, handles the
 *     interactive command loop, and prints search results according to
 *     the project specification.
 */

#include "Gerp.h"
#include "FSTree.h"
#include "DirNode.h"
#include "processing.h"

#include <iostream>
#include <fstream>
#include <set>

using namespace std;

/*
 * name: Gerp
 * purpose:
 *     Construct an empty gerp search engine.
 * arguments:
 *     none
 * returns:
 *     none
 */
Gerp::Gerp()
{
    /* nothing else to initialize */
}

/*
 * name: ~Gerp
 * purpose:
 *     Destroy the gerp object.
 * arguments:
 *     none
 * returns:
 *     none
 */
Gerp::~Gerp()
{
    /* vectors and hash table clean themselves up */
}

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
void Gerp::buildIndex(const string &rootDirectory)
{
    FSTree tree(rootDirectory);
    DirNode *root = tree.getRoot();

    if (root != nullptr) {
        traverseAndIndex(root, rootDirectory);
    }
}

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
void Gerp::queryLoop(const string &outputFileName)
{
    ofstream outFile(outputFileName);
    string commandLine;

    while (true) {
        cout << "Query? ";

        if (not getline(cin, commandLine)) {
            cout << "Goodbye! Thank you and have a nice day." << endl;
            return;
        }

        if (not processCommand(commandLine, outFile)) {
            return;
        }
    }
}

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
void Gerp::traverseAndIndex(DirNode *node, const string &path)
{
    for (int i = 0; i < node->numFiles(); i++) {
        string filePath = path + "/" + node->getFile(i);
        indexFile(filePath);
    }

    for (int i = 0; i < node->numSubDirs(); i++) {
        DirNode *subDir = node->getSubDir(i);
        string subPath = path + "/" + subDir->getName();
        traverseAndIndex(subDir, subPath);
    }
}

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
void Gerp::indexFile(const string &filePath)
{
    ifstream input(filePath);
    string line;
    int lineNumber = 1;
    int fileId = addFilePath(filePath);

    while (getline(input, line)) {
        int lineId = addLineRecord(fileId, lineNumber, line);
        indexLine(line, lineId);
        lineNumber++;
    }
}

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
void Gerp::indexLine(const string &line, int lineId)
{
    vector<string> tokens = splitIntoTokens(line);
    set<string> seenVariantsOnLine;

    for (int i = 0; i < (int)tokens.size(); i++) {
        string processed = stripNonAlphaNum(tokens[i]);

        if (processed == "") {
            continue;
        }

        if (seenVariantsOnLine.find(processed) ==
            seenVariantsOnLine.end()) {
            index.insert(processed, lineId);
            seenVariantsOnLine.insert(processed);
        }
    }
}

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
bool Gerp::processCommand(const string &commandLine, ofstream &outFile)
{
    if (commandLine == "@q" or commandLine == "@quit") {
        cout << "Goodbye! Thank you and have a nice day." << endl;
        return false;
    }

    if (startsWith(commandLine, "@f ")) {
        string newFileName = trimLeadingSpaces(removePrefix(commandLine,
                                                            "@f"));
        outFile.close();
        outFile.open(newFileName);
        return true;
    }

    if (startsWith(commandLine, "@i ")) {
        string queryLine = trimLeadingSpaces(removePrefix(commandLine,
                                                          "@i"));
        processInsensitiveQueries(queryLine, outFile);
        return true;
    }

    if (startsWith(commandLine, "@insensitive ")) {
        string queryLine = trimLeadingSpaces(removePrefix(commandLine,
                                                          "@insensitive"));
        processInsensitiveQueries(queryLine, outFile);
        return true;
    }

    processDefaultQueries(commandLine, outFile);
    return true;
}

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
void Gerp::processDefaultQueries(const string &queryLine, ofstream &outFile)
{
    vector<string> tokens = splitIntoTokens(queryLine);

    for (int i = 0; i < (int)tokens.size(); i++) {
        runCaseSensitiveQuery(tokens[i], outFile);
    }
}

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
void Gerp::processInsensitiveQueries(const string &queryLine,
                                     ofstream &outFile)
{
    vector<string> tokens = splitIntoTokens(queryLine);

    for (int i = 0; i < (int)tokens.size(); i++) {
        runCaseInsensitiveQuery(tokens[i], outFile);
    }
}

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
void Gerp::runCaseSensitiveQuery(const string &query, ofstream &outFile)
{
    string processed = stripNonAlphaNum(query);

    if (processed == "") {
        outFile << query
                << " Not Found. Try with @insensitive or @i."
                << endl;
        return;
    }

    string lowerKey = toLowerCase(processed);
    WordEntry *entry = index.findEntry(lowerKey);

    if (entry == nullptr) {
        outFile << query
                << " Not Found. Try with @insensitive or @i."
                << endl;
        return;
    }

    for (int i = 0; i < (int)entry->variants.size(); i++) {
        if (entry->variants[i].originalWord == processed) {
            for (int j = 0; j < (int)entry->variants[i].lineIds.size(); j++) {
                printLineById(entry->variants[i].lineIds[j], outFile);
            }
            return;
        }
    }

    outFile << query
            << " Not Found. Try with @insensitive or @i."
            << endl;
}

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
void Gerp::runCaseInsensitiveQuery(const string &query, ofstream &outFile)
{
    string processed = stripNonAlphaNum(query);

    if (processed == "") {
        outFile << query << " Not Found." << endl;
        return;
    }

    string lowerKey = toLowerCase(processed);
    WordEntry *entry = index.findEntry(lowerKey);

    if (entry == nullptr) {
        outFile << query << " Not Found." << endl;
        return;
    }

    set<int> uniqueLineIds;

    for (int i = 0; i < (int)entry->variants.size(); i++) {
        for (int j = 0; j < (int)entry->variants[i].lineIds.size(); j++) {
            uniqueLineIds.insert(entry->variants[i].lineIds[j]);
        }
    }

    if (uniqueLineIds.empty()) {
        outFile << query << " Not Found." << endl;
        return;
    }

    for (set<int>::iterator it = uniqueLineIds.begin();
         it != uniqueLineIds.end(); ++it) {
        printLineById(*it, outFile);
    }
}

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
void Gerp::printLineById(int lineId, ofstream &outFile) const
{
    const LineRecord &record = lines[lineId];

    outFile << filePaths[record.fileId]
            << ":"
            << record.lineNumber
            << ": "
            << record.text
            << endl;
}

/*
 * name: addFilePath
 * purpose:
 *     Store one file path and return its file ID.
 * arguments:
 *     filePath - full path to a file
 * returns:
 *     file ID assigned to that path
 */
int Gerp::addFilePath(const string &filePath)
{
    filePaths.push_back(filePath);
    return filePaths.size() - 1;
}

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
int Gerp::addLineRecord(int fileId, int lineNumber, const string &text)
{
    LineRecord record;
    record.fileId = fileId;
    record.lineNumber = lineNumber;
    record.text = text;

    lines.push_back(record);
    return lines.size() - 1;
}