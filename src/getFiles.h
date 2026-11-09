#ifndef GETFILES_H
#define GETFILES_H

// Standard C Libraries
#include <stdio.h>
#include <dirent.h>
#include <errno.h>
#include <string.h>

// Custom C Libraries
#include "stack.h"

// Function Declarations
int getFiles(char* dirName, STACK* files);

#endif
