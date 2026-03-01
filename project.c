#define CV_IGNORE_DEBUG_BUILD_GUARD
#define _CRT_SECURE_NO_WARNINGS


#include <opencv2/imgcodecs/imgcodecs_c.h>
#include <opencv2/core/core_c.h>
#include <opencv2/highgui/highgui_c.h>

#include "view.h"
#include "linkedList.h"
#include "newOrLoad.h"

enum gif {Exit, Add, Remove, ChangeIndex, ChangeDuration, ChangeDurationAll, List, Play, Save, revers};



int main(void)
{
	int start = 0;
	FrameNode* first = NULL;
	enum gif option = -1;
	char name[STR_LEN] = { 0 };
	int durat = 0;
	FILE* file = NULL;
	char projectPath[STR_LEN] = { 0 };
	FrameNode* rev = NULL;

	printf("Welcome to maghsimim movie maker! what you like to do\n0- Create a new movie\n1- Play a load movie\n");
	scanf("%d", &start);
	getchar();
	while (start != 0 && start != 1)
	{
		printf("Invalid input try again");
	}

	if (start == 1)
	{
		do
		{
			printf("Enter the project file's path:\n");
			myFgets(projectPath);
			first = loadProject(projectPath);
		} while (first == NULL);
	}
	
	do {
		printf("\nWhat would you like to do?\n[0] Exit\n[1] Add new Frame\n[2] Remove a Frame\n[3] Change frame index\n[4] Change frame duration\n[5] Change duration of all frames\n[6] List frames\n[7] Play movie!\n[8] Save project\n[9] Play movie reversed\n");
		printf("Enter op: ");
		scanf("%d", &option);
		getchar();
		if (option < 0 || option > 9)
		{
			do {
				printf("Invaild op try again: ");
				scanf("%d", &option);
			} while (option < 0 || option > 8);

		}
		switch (option) 
		{
			case Exit:
				freeList(first);
				printf("Bye Bye!");
				break;
			case Add:
				first = addFrame(first);
				break;
			case Remove:
				printf("Enter name to remove: ");
				myFgets(name);
				removeFrame(&first,name,TRUE);
				break;

			case ChangeIndex:
				printf("Enter name to switch: ");
				myFgets(name);
				changeFrameIndex(&first, name);
				break;

			case ChangeDuration:
				printf("Enter name to change: ");
				myFgets(name);
				changeDuration(first, name);
				break;

			case ChangeDurationAll:
				printf("Enter duration to change: ");
				scanf("%d", &durat);
				changeDurationToAll(first, durat);
				break;

			case List:
				printFrames(first);
				break;
			case Play:
				play(first);
				break;
			case Save:
				saveToFile(first, file);
				break;
			case revers:
				rev = reverseVideo(first);
				play(rev);
		}

	}while (option != Exit);
	getchar();
	return 0;
}
