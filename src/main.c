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
	return 0;
}
