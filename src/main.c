#include "getFiles.h"

typedef struct {
	char* explanation;
	char* args;
	char* ret;
	char* note;
	char* funcDeclaration;
} FuncDocInfo;

#include <stdbool.h>
int parseFile(char* pathOfFile) {
	FILE* file;
	if((file = fopen(pathOfFile, "r")) == NULL) {
		fprintf(stderr, "Failed to fopen() --> %s\n", pathOfFile);
		return -1;
	}

	char lineBuf[1024];
	bool isComment = false;
	while(fgets(lineBuf, sizeof(lineBuf), file) != NULL) {
		if(lineBuf[0] == '/' && lineBuf[1] == '*') {
			isComment = true;
		}

		if(isComment == false) {
			continue;
		}

		char* keyword;
		if((keyword = strcasestr(lineBuf, "Explanation: ")) != NULL) {
			if(*(keyword + 13) == '\n' || *(keyword + 13) == '\0') {
				continue;
			}

			printf("Explanation = %s", keyword + 13);

			continue;
		}

		if((keyword = strcasestr(lineBuf, "Arguments:")) != NULL ||
		   (keyword = strcasestr(lineBuf, "Argument:")) != NULL)
		{
			printf("Arguments\n");

			char* ret;
			while((ret = fgets(lineBuf, sizeof(lineBuf), file)) != NULL) {
				if((keyword = strcasestr(lineBuf, "(")) == NULL) {
					break;
				}

				if(strcasestr(keyword, ") --> ") == NULL) {
					break;
				}

				keyword++;
				char argsBuf[strlen(lineBuf) + 1];
				int i;
				for(i = 0; *keyword != ')'; keyword++){
					if(i == strlen(lineBuf)) {
						break;
					}

					argsBuf[i] = *keyword;

					i++;
				}
				argsBuf[i] = '\0';

				printf("\t%s = ", argsBuf);

				keyword = strcasestr(keyword, ">");
				strcpy(argsBuf, keyword + 2);

				printf("%s", argsBuf);
			}
			if(ret == NULL) {
				break;
			}
		}

		if((keyword = strcasestr(lineBuf, "Return:")) != NULL) {
			printf("Return\n");

			char* ret;
			while((ret = fgets(lineBuf, sizeof(lineBuf), file)) != NULL) {
				if((keyword = strcasestr(lineBuf, "--> ")) == NULL) {
					break;
				}

				if((keyword = strcasestr(lineBuf, "Success")) != NULL) {
					keyword = strcasestr(keyword, "--> ");
					keyword = keyword + 4;
					char successBuf[strlen(keyword) + 1];
					strcpy(successBuf, keyword);

					printf("\tSuccess = %s", successBuf);
				} else if((keyword = strcasestr(lineBuf, "Error")) != NULL) {
					keyword = strcasestr(keyword, "--> ");
					keyword = keyword + 4;
					char errorBuf[strlen(keyword) + 1];
					strcpy(errorBuf, keyword);

					printf("\tError = %s", errorBuf);
				}
			}
			if(ret == NULL) {
				break;
			}
		}

		if((keyword = strcasestr(lineBuf, "Note: ")) != NULL) {
			if(*(keyword + 6) == '\n' || *(keyword + 6) == '\0') {
				continue;
			}

			printf("Note = %s", keyword + 6);

			continue;
		}

		if(strstr(lineBuf, "*/") != NULL) {
			if(fgets(lineBuf, sizeof(lineBuf), file) == NULL) {
				break;
			}

			char* lineEnder;
			if((lineEnder = strstr(lineBuf, ")")) == NULL) {
				isComment = false;
				continue;
			}

			if(*(lineEnder + 1) != '\n' || *(lineEnder + 1) != '\0') {
				*(lineEnder + 1) = '\n';
				*(lineEnder + 2) = '\0';
				printf("%s\n", lineBuf);
				isComment = false;
				continue;
			}
			lineEnder = NULL;

			printf("%s\n", lineBuf);
			isComment = false;
		}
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
	printf("=======================================================================\n");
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
		printf("=======================================================================\n");
		testCount++;
	}
	printf("\nnumber of files: %d\n", testCount);

	free_stack(&files);

	return 0;
}
