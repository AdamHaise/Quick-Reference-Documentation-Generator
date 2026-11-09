#include <stdio.h>
#include <dirent.h>
#include <errno.h>
#include <string.h>
#include "stack.h"

int getFiles(char* dirName, STACK* files) {
	// opening passed directory
	DIR* dirPtr;
	if((dirPtr = opendir(dirName)) == NULL) {
		fprintf(stderr, "Failed to open directory!!!\n");
		return -1;
	}

	// local directory stack
	STACK dirs = NULL;

	// reading opened directory
	struct dirent* de;
	errno = 0;
	int dirCount = 0;
	while((de = readdir(dirPtr)) != NULL) {
		if(de->d_type == DT_DIR) {
			// skipping back and current directory links
			if(strncmp(de->d_name, ".", sizeof(de->d_name)) == 0 ||
			   strncmp(de->d_name, "..", sizeof(de->d_name)) == 0) {
				continue;
			}

			// making new directory buffer for directory entry
			size_t dirEntNameLength = strlen(dirName) + 2 + sizeof(de->d_name);
			char* dirEntName = (char*) malloc(dirEntNameLength);
			snprintf(dirEntName, dirEntNameLength, "%s/%s", dirName, de->d_name);

			// pushing directory buffer to local stack
			if(push_stack(&dirs, dirEntName) == -1) {
				if(closedir(dirPtr) == -1) {
					fprintf(stderr, "Error with closedir()!!!\n");
					return -1;
				}
				return -1;
			}

			dirEntName = NULL;
			dirCount++;
		} else if(de->d_type == DT_REG) {
			// if last chars in file name are not equal to .c or .h then skip
			if((de->d_name[strlen(de->d_name) - 2] != '.' &&
			    de->d_name[strlen(de->d_name) - 1] != 'c')
			   ||
			   (de->d_name[strlen(de->d_name) - 2] != '.' &&
			    de->d_name[strlen(de->d_name) - 1] != 'h')
			  ) {
				continue;
			}

			// making new file buffer for directory entry
			size_t dirEntNameLength = strlen(dirName) + 2 + sizeof(de->d_name);
			char* dirEntName = (char*) malloc(dirEntNameLength);
			snprintf(dirEntName, dirEntNameLength, "%s/%s", dirName, de->d_name);

			// pushing file buffer to passed files stack
			if(push_stack(files, dirEntName) == -1) {
				if(closedir(dirPtr) == -1) {
					fprintf(stderr, "Error with closedir()!!!\n");
					return -1;
				}
				return -1;
			}

			printf("%s\n", dirEntName);
			dirEntName = NULL;
		}
	}

	// error checking readdir()
	if(errno == EBADF) {
		fprintf(stderr, "Error with readdir()!!!\n");
		return -1;
	}

	// clean up open directory
	if(closedir(dirPtr) == -1) {
		fprintf(stderr, "Error with closedir()!!!\n");
		return -1;
	}

	// base case: if leaf directory then return
	if(dirCount == 0) {
		return 0;
	}

	// recursive directory traversal
	char* nextDir;
	while((nextDir = (char*) pop_stack(&dirs)) != NULL) {
		if(getFiles(nextDir, files) == -1) {
			return -1;
		}
	}

	// clean local stack
	free_stack(&dirs);

	return 0;
}

int main() {
	// Directory traversal
	STACK files = NULL;
	printf("Files Found:\n");
	if(getFiles(".", &files) == -1) {
		// clean up on error
		void* item;
		while((item = pop_stack(&files)) != NULL) {
			free(item);
			item = NULL;
		}
		free_stack(&files);
		return 1;
	}
	printf("\n");

	printf("poping files:\n");
	int testCount = 0;
	char* file;
	while((file = (char*) pop_stack(&files)) != NULL) {
		printf("%s\n", file);
		free(file);
		file = NULL;
		testCount++;
	}
	printf("\nnumber of files: %d\n", testCount);

	free_stack(&files);

	return 0;
}
