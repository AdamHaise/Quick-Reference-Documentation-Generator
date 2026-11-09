#include "getFiles.h"

int parseFile(char* pathOfFile) {
	FILE* file;
	if((file = fopen(pathOfFile, "r")) == NULL) {
		fprintf(stderr, "Failed to fopen() --> %s\n", pathOfFile);
		return -1;
	}

	char lineBuf[1024];
	while(fgets(lineBuf, sizeof(lineBuf), file) != NULL) {
		if(lineBuf[0] != '/' && lineBuf[1] != '*') {
			continue;
		}

		printf("%s", lineBuf);
		while(fgets(lineBuf, sizeof(lineBuf), file) != NULL) {
			if(lineBuf[0] != '*' && lineBuf[1] != '/') {
				printf("%s", lineBuf);
				continue;
			}

			printf("%s", lineBuf);

			if(fgets(lineBuf, sizeof(lineBuf), file) != NULL) {
				printf("%s", lineBuf);
			}

			break;
		} 

		printf("\n");
	}

	if(fclose(file) != 0) {
		fprintf(stderr, "Failed to fclose() --> %s\n", pathOfFile);
		return -1;
	}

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
	printf("\n=======================================================================\n");
	int testCount = 0;
	char* file;
	while((file = (char*) pop_stack(&files)) != NULL) {
		printf("%s", file);
		printf("\n=======================================================================\n\n");
		if(parseFile(file) == -1) {
			return 1;
		}
		free(file);
		file = NULL;
		printf("\n=======================================================================\n");
		testCount++;
	}
	printf("\nnumber of files: %d\n", testCount);

	free_stack(&files);

	return 0;
}
