#include <stdio.h>
#include <dirent.h>
#include <errno.h>
#include "stack.h"

int main() {
	DIR* dirPtr = opendir(".");
	if(dirPtr == NULL) {
		fprintf(stderr, "Failed to open directory!!!\n");
		return 1;
	}

	struct dirent* de;
	errno = 0;
	while((de = readdir(dirPtr)) != NULL) {
		if(de->d_type == DT_DIR) {
			printf(
				"name = %s\n"
				"type = %s\n",
				de->d_name,
				"Directory"
			);
		} else if(de->d_type == DT_REG) {
			printf(
				"name = %s\n"
				"type = %s\n",
				de->d_name,
				"File"
			);
		}
		printf("\n");
	}
	if(errno == EBADF) {
		fprintf(stderr, "Error with readdir()!!!\n");
		return 1;
	}

	if(closedir(dirPtr) == -1) {
		fprintf(stderr, "Error with closedir()!!!\n");
		return 1;
	}

	int one = 1;
	int two = 2;
	int three = 3;

	push_stack(&one);
	printf("push_stack() --> %d\n", one);
	push_stack(&two);
	printf("push_stack() --> %d\n", two);
	push_stack(&three);
	printf("push_stack() --> %d\n\n", three);

	printf("pop_stack() --> %d\n", *((int*) pop_stack()));
	printf("pop_stack() --> %d\n", *((int*) pop_stack()));
	printf("pop_stack() --> %d\n", *((int*) pop_stack()));

	free_stack();

	return 0;
}
