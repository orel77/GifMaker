#include "linkedList.h"

// Reads a string from the user input, removing the newline character
// Input: str - the string to store the user input
// Output: None
void myFgets(char str[])
{
	fgets(str, STR_LEN, stdin);
	str[strcspn(str, "\n")] = 0;
}

// Frees the memory allocated for a node
// Input: curr - the current node to be freed
// Output: None
void freeNode(FrameNode* curr)
{
	free(curr->frame->path);
	free(curr->frame->name);
	free(curr->frame);
	free(curr);
}

// Frees the memory allocated for the entire linked list
// Input: curr - the current node in the linked list
// Output: None
void freeList(FrameNode* curr)
{
	if (curr)
	{
		freeList(curr->next);
		freeNode(curr);
	}
}

// Adds a new frame to the linked list
// Input: head - the head of the linked list
// Output: The updated head of the linked list
FrameNode* addFrame(FrameNode* head)
{
	printf("*** creating a new frame ***\n");
	FrameNode* newNode = (FrameNode*)malloc(sizeof(FrameNode));
	Frame* newFrame = (Frame*)malloc(sizeof(Frame));
	newNode->frame = newFrame;
	newNode->next = NULL;

	char filePath[STR_LEN] = { 0 };
	printf("Please Enter file Path: ");
	myFgets(filePath);
	FILE* file = NULL;
	file = fopen(filePath, "rb");
	if (file == NULL)
	{
		printf("Invalid file path\n");
		return 0;
	}
	else
	{
		fclose(file);
	}
	newFrame->path = (char*)malloc(sizeof(char) * (strlen(filePath) + 1));
	strcpy(newFrame->path, filePath);

	printf("Enter duration: ");
	scanf("%d", &newFrame->duration);
	getchar();

	char frameName[STR_LEN] = { 0 };
	printf("Enter frame name: ");
	myFgets(frameName);
	newFrame->name = (char*)malloc(sizeof(char) * (strlen(frameName) + 1));
	FrameNode* current = head;
	while (current != NULL)
	{
		if (strcmp(current->frame->name, frameName) == 0)
		{
			printf("The name is already taken, Try another name: ");
			myFgets(frameName);
			current = head;
		}
		else
		{
			current = current->next;
		}
	}

	newFrame->name = (char*)malloc(sizeof(char) * (strlen(frameName + 1)));
	strcpy(newFrame->name, frameName);

	current = head;
	if (head == NULL)
	{
		head = newNode;
	}
	else
	{
		while (current->next != NULL)
		{
			current = current->next;
		}
		current->next = newNode;
	}
	return head;
}

// Returns the number of frames in the linked list
// Input: curr - the current node in the linked list
// Output: The number of frames in the linked list
int getAmountOfIndexes(FrameNode* curr)
{
	if (!curr)
	{
		return 0;
	}
	return getAmountOfIndexes(curr->next) + 1;
}

// Finds the previous node of the frame with the specified name
// Input: head - the head of the linked list
//        name - the name of the frame to find
// Output: The previous node of the frame with the specified name
FrameNode* findPreviousFrame(FrameNode* head, char* name)
{
	FrameNode* curr = head;
	if (!curr)
	{
		return NULL;
	}
	if (!strcmp(curr->frame->name, name))
	{
		return curr;
	}
	while (curr->next && strcmp(curr->next->frame->name, name))
	{
		curr = curr->next;
	}
	if (curr->next && !strcmp(curr->next->frame->name, name))
	{
		return curr;
	}
	return NULL;
}

// Removes a frame with the specified name from the linked list
// Input: head - a double pointer to the head of the linked list
//        name - the name of the frame to remove
//        toFreeFrame - a flag indicating whether to free the frame memory
// Output: The removed node or NULL if the frame is not found
FrameNode* removeFrame(FrameNode** head, char* name, bool toFreeFrame)
{
	FrameNode* prev = NULL;
	FrameNode* toDelete = NULL;

	prev = findPreviousFrame(*head, name);
	if (!prev)
	{
		printf("Invalid frame name");
		return 0;
	}
	if (!strcmp(prev->frame->name, name))
	{
		toDelete = *head;
		*head = (*head)->next;
	}
	else
	{
		toDelete = prev->next;
		prev->next = toDelete->next;
	}

	if (toFreeFrame)
	{
		freeNode(toDelete);
		return NULL;
	}
	return toDelete;
}

// Changes the position of a frame in the linked list based on its index
// Input: head - a double pointer to the head of the linked list
//        name - the name of the frame to change the index
// Output: None
FrameNode* changeFrameIndex(FrameNode** head, char* name)
{
	FrameNode* frame = removeFrame(head, name, false);
	FrameNode* curr = *head;
	int index = 0;
	printf("Enter Index to place the frame: ");
	scanf("%d", &index);
	int i = 1;
	if (index == 1)
	{
		*head = frame;
		(*head)->next = curr;
		return;
	}
	for (i = 1; i < index - 1 && curr->next; i++)
	{
		curr = curr->next;
	}
	frame->next = curr->next;
	curr->next = frame;
}

// Changes the duration of a frame with the specified name
// Input: head - the head of the linked list
//        name - the name of the frame to change the duration
// Output: None
void changeDuration(FrameNode* head, char name[STR_LEN])
{
	int dur = 0;
	printf("Enter duration to change: ");
	scanf("%d", &dur);
	while (head)
	{
		if (strcmp(head->frame->name, name) == 0)
		{
			head->frame->duration = dur;
			break;
		}
		else
		{
			head = head->next;
		}
	}
	if (strcmp(head->frame->name, name) != 0)
	{
		printf("Name was Not found");
	}
}

// Changes the duration of all frames in the linked list to a specified value
// Input: head - the head of the linked list
//        dur - the new duration value
// Output: None
void changeDurationToAll(FrameNode* head, int dur)
{
	if (head)
	{
		head->frame->duration = dur;
		changeDurationToAll(head->next, dur);
	}
}

// Prints the information of all frames in the linked list
// Input: curr - the current node in the linked list
// Output: None
void printFrames(FrameNode* curr)
{
	if (curr)
	{
		printf("Name: %s, Duration: %d, Path: %s\n", curr->frame->name, curr->frame->duration, curr->frame->path);
		printFrames(curr->next);
	}
}

// Reverses the order of frames in the linked list
// Input: head - the head of the linked list
// Output: The head of the reversed linked list
FrameNode* reverseVideo(FrameNode* head)
{
	FrameNode* reversedHead = NULL;
	FrameNode* current = head;
	while (current != NULL)
	{
		FrameNode* newNode = (FrameNode*)malloc(sizeof(FrameNode));
		newNode->frame = current->frame;
		newNode->next = reversedHead;
		reversedHead = newNode;
		current = current->next;
	}
	return reversedHead;
}
