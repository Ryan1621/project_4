/*
 * Name: Xinyue Chang and Ran Huo
 * Date: April 17, 2026
 * Assignment Title: CS 15 Project 4: gerp
 * Purpose:
 *     This file contains the driver for the gerp program. It checks
 *     command line arguments, builds the search index for the given
 *     directory, and then runs the interactive query loop.
 */

#include "Gerp.h"

#include <cstdlib>
#include <iostream>

using namespace std;

/*
 * name: main
 * purpose:
 *     Run the gerp program by checking command line arguments,
 *     building the file index, and starting the query loop.
 * arguments:
 *     argc - number of command line arguments
 *     argv - array of command line argument strings
 * returns:
 *     EXIT_SUCCESS if the program runs normally
 *     EXIT_FAILURE if the command line usage is invalid
 */
int main(int argc, char *argv[])
{
    if (argc != 3) {
        cerr << "Usage: ./gerp inputDirectory outputFile" << endl;
        return EXIT_FAILURE;
    }

    Gerp gerp;
    gerp.buildIndex(argv[1]);
    gerp.queryLoop(argv[2]);

    return EXIT_SUCCESS;
}