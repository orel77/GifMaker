#ifndef LINKEDLISTH
#define LINKEDLISTH

#define FALSE 0
#define TRUE !FALSE
#define STR_LEN 200

#define CV_IGNORE_DEBUG_BUILD_GUARD
#define _CRT_SECURE_NO_WARNINGS

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

// Frame struct
typedef struct Frame
{
	char*		name;
	unsigned int	duration;
	char*		path;  
} Frame;


// Link (node) struct
typedef struct FrameNode
{
	Frame* frame;
	struct FrameNode* next;
} FrameNode;


void printFrames(FrameNode* curr);
void changeDurationToAll(FrameNode* head, int dur);
void changeDuration(FrameNode* head, char name[STR_LEN]);
FrameNode* changeFrameIndex(FrameNode* list, char name[STR_LEN]);
FrameNode* removeFrame(FrameNode* list, char name[]);
int getAmountOfIndexes(FrameNode* head);
FrameNode* addFrame(FrameNode* head);
void freeList(FrameNode* first);
void freeNode(FrameNode* curr);
void myFgets(char str[]);
FrameNode* findPreviousFrame(FrameNode* head, char* name);
FrameNode* reverseVideo(FrameNode* head);

#endif
