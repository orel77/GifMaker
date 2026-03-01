#ifndef LINKEDLISTH

#define FALSE 0
#define TRUE !FALSE
#define STR_LEN 200

#define CV_IGNORE_DEBUG_BUILD_GUARD
#define _CRT_SECURE_NO_WARNINGS

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include "LinkedList.h"

void saveToFile(FrameNode* list, FILE* file);
FrameNode* loadProject(char* path);

#endif