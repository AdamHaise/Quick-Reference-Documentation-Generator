#include "getFiles.h"

/*
 * Explanation: recursively gets the relative path for all .c and .h files in current directory tree
 *
 * Arguments:
 * 	(dirName) --> char pointer for current relative directory path
 * 	(files) --> stack pointer for pushing relative file paths
 *
 * Return:
 *	Success --> 0
 *	Error	--> -1
*/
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
		free(nextDir);
		nextDir = NULL;
	}

	// clean local stack
	free_stack(&dirs);

	return 0;
}
