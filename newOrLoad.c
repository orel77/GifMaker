#include "newOrLoad.h"
#include "linkedList.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

#define LEN 300

// Saves the frames in the linked list to a file
// Input: list - the head of the linked list
//        file - a pointer to the file to save the frames
// Output: None
void saveToFile(FrameNode* list, FILE* file)
{
	FrameNode* curr = list;
	char filePath[STR_LEN] = { 0 };
	printf("Enter file path to save: ");
	myFgets(filePath);
	file = fopen(filePath, "w");
	if (file == NULL)
	{
		printf("Error opening the file");
		return 0;
	}
	while (curr != NULL)
	{
		fprintf(file, "%s,%d,%s\n", curr->frame->name, curr->frame->duration, curr->frame->path);
		curr = curr->next;
	}
	fclose(file);
}

// Loads a project from a file and creates a linked list of frames
// Input: path - the path of the file to load
// Output: The head of the loaded linked list or NULL if an error occurred
FrameNode* loadProject(char* path)
{
	FILE* file = NULL;
	char buff[LEN] = { 0 };
	char* tmp = NULL;
	FrameNode* head = NULL;
	FrameNode* curr = NULL;
	Frame* newFrame = NULL;
	FrameNode* newNode = NULL;
	file = fopen(path, "r");
	if (!file)
	{
		printf("Invalid path name\n");
		return NULL;
	}

	while (fgets(buff, LEN, file)) // read from file to buffer the nodes
	{
		newFrame = (Frame*)malloc(sizeof(Frame));
		buff[strcspn(buff, "\n")] = 0;

		tmp = strtok(buff, ","); //split the code by ','
		newFrame->name = (char*)malloc((strlen(tmp) + 1) * sizeof(char));
		strcpy(newFrame->name, tmp);

		tmp = strtok(NULL, ",");
		newFrame->duration = atoi(tmp);

		tmp = strtok(NULL, ",");
		newFrame->path = (char*)malloc((strlen(tmp) + 1) * sizeof(char));
		strcpy(newFrame->path, tmp);

		newNode = (FrameNode*)malloc(sizeof(FrameNode));
		newNode->frame = newFrame;
		newNode->next = NULL;
		if (head)
		{
			curr->next = newNode;
			curr = curr->next;
		}
		else
		{
			head = newNode;
			curr = head;
		}
	}
	printf("Project loaded successfully\n");
	fclose(file);
	return head;
}
