#include <stdio.h>
#include <dirent.h>
#include <errno.h>
#include "stack.h"

int getFiles(char* dirName, STACK dirs, STACK files) {
	DIR* dirPtr = opendir(dirName);
	if(dirPtr == NULL) {
		fprintf(stderr, "Failed to open directory!!!\n");
		return -1;
	}

	struct dirent* de;
	errno = 0;
	while((de = readdir(dirPtr)) != NULL) {
		if(de->d_type == DT_DIR) {
			// printf(
			// 	"name = %s\n"
			// 	"type = %s\n",
			// 	de->d_name,
			// 	"Directory"
			// );

			// need to have a malloc()ed buffer for the de->d_name
			// before pushing to stack because the address is not there after pop
			if(push_stack(&dirs, de->d_name) == -1) { return -1; }
			printf("In function --> %p\n", de->d_name);
		} else if(de->d_type == DT_REG) {
			// printf(
			// 	"name = %s\n"
			// 	"type = %s\n",
			// 	de->d_name,
			// 	"File"
			// );
			if(push_stack(&files, de->d_name) == -1) { return -1; }
		}
		printf("\n");
	}
	if(errno == EBADF) {
		fprintf(stderr, "Error with readdir()!!!\n");
		return -1;
	}

	if(closedir(dirPtr) == -1) {
		fprintf(stderr, "Error with closedir()!!!\n");
		return -1;
	}

	return 0;
}

int main() {
	// Directory traversal
	STACK dirs = NULL;
	STACK files = NULL;
	getFiles(".", dirs, files);

	char* dir;
	while((dir = (char*) pop_stack(&dirs)) != NULL) {
		printf("%s\n", dir);
		printf("poping stack --> %p\n", dir);
	}

	char* file;
	while((file = (char*) pop_stack(&files)) != NULL) {
		printf("%s\n", file);
	}

	free_stack(&dirs);
	free_stack(&files);

	// stack test
	// STACK stack = NULL;
	// STACK stack2 = NULL;

	// int one = 1;
	// int two = 2;
	// int three = 3;

	// push_stack(&stack, &one);
	// printf("push_stack() --> %d\n", one);
	// push_stack(&stack, &two);
	// printf("push_stack() --> %d\n", two);
	// push_stack(&stack, &three);
	// printf("push_stack() --> %d\n\n", three);

	// push_stack(&stack2, &one);
	// printf("push_stack() --> %d\n", one);
	// push_stack(&stack2, &two);
	// printf("push_stack() --> %d\n", two);
	// push_stack(&stack2, &three);
	// printf("push_stack() --> %d\n\n", three);

	// printf("pop_stack() for stack --> %d\n", *((int*) pop_stack(&stack)));
	// printf("pop_stack() for stack --> %d\n", *((int*) pop_stack(&stack)));
	// printf("pop_stack() for stack --> %d\n", *((int*) pop_stack(&stack)));

	// printf("pop_stack() for stack2 --> %d\n", *((int*) pop_stack(&stack2)));
	// printf("pop_stack() for stack2 --> %d\n", *((int*) pop_stack(&stack2)));
	// printf("pop_stack() for stack2 --> %d\n", *((int*) pop_stack(&stack2)));

	// free_stack(&stack);
	// free_stack(&stack2);

	return 0;
}
