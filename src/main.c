#include "getFiles.h"

typedef struct {
	char* explanation;
	char* args[20];
	char* argsExplanation[20];
	char* retSuccess;
	char* retError;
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
	FuncDocInfo* FDI;
	bool isComment = false;
	int readingFileStatus = 0;
	while(fgets(lineBuf, sizeof(lineBuf), file) != NULL) {
		if(lineBuf[0] == '/' && lineBuf[1] == '*') {
			FDI = (FuncDocInfo*) malloc(sizeof(FuncDocInfo));
			if(FDI == NULL) {
				fprintf(stderr, "Failed to malloc() for FuncDocInfo*\n");
				readingFileStatus = -1;
				break;
			}

			FDI->explanation = NULL;
			for(int i = 0; i < (sizeof(FDI->args) / sizeof((FDI->args)[0])); i++) {
				(FDI->args)[i] = NULL;
			}
			for(int i = 0; i < (sizeof(FDI->argsExplanation) / sizeof((FDI->argsExplanation)[0])); i++) {
				(FDI->argsExplanation)[i] = NULL;
			}
			FDI->retSuccess = NULL;
			FDI->retError = NULL;
			FDI->note = NULL;
			FDI->funcDeclaration = NULL;

			isComment = true;
		}

		if(isComment == false) {
			continue;
		}

		char* keyword;
		if((keyword = strcasestr(lineBuf, "Explanation: ")) != NULL) {
			keyword = keyword + 13;
			if(*(keyword) == '\n' || *(keyword) == '\0') {
				continue;
			}

			char* explainPtr = (char*) malloc(sizeof(char) * (strlen(keyword) + 1));
			if(explainPtr == NULL) {
				fprintf(stderr, "Failed to malloc() for explainPtr\n");
				readingFileStatus = -1;
				break;
			}

			strcpy(explainPtr, keyword);
			FDI->explanation = explainPtr;
			explainPtr = NULL;

			printf("Explanation = %s", FDI.explanation); // REMOVE LATER

			continue;
		}

		if((keyword = strcasestr(lineBuf, "Arguments:")) != NULL ||
		   (keyword = strcasestr(lineBuf, "Argument:")) != NULL)
		{
			printf("Arguments\n"); // REMOVE LATER

			char* ret;
			while((ret = fgets(lineBuf, sizeof(lineBuf), file)) != NULL) {
				if((keyword = strcasestr(lineBuf, "(")) == NULL) {
					break;
				}

				if(strcasestr(keyword, ") --> ") == NULL) {
					break;
				}

				keyword++;
				//probably can reduce size of argsBuf by using keyword instead of lineBuf
				char* argsBuf = (char*) malloc(sizeof(char) * (strlen(lineBuf) + 1));
				if(argsBuf == NULL) {
					fprintf(stderr, "Failed to malloc() for argsBuf\n");
					readingFileStatus = -1;
					ret = NULL;
					break;
				}
				int i;
				for(i = 0; *keyword != ')'; keyword++){
					if(i == strlen(lineBuf)) {
						break;
					}

					argsBuf[i] = *keyword;

					i++;
				}
				argsBuf[i] = '\0';
				for(i = 0; i < (sizeof(FDI->args) / sizeof((FDI->args)[0])); i++) {
					if((FDI->args)[i] == NULL) {
						(FDI->args)[i] = argsBuf;
						break;
					}
				}
				argsBuf = NULL;

				printf("\t%s = ", (FDI->args)[i]); // REMOVE LATER

				keyword = strcasestr(keyword, ">");
				//probably can reduce size of argsExplanationBuf by using keyword instead of lineBuf
				char* argsExplanationBuf = (char*) malloc(sizeof(char) * (strlen(lineBuf) + 1));
				if(argsExplanationBuf == NULL) {
					fprintf(stderr, "Failed to malloc() for argsExplanationBuf\n");
					readingFileStatus = -1;
					ret = NULL;
					break;
				}
				strcpy(argsExplanationBuf, keyword + 2);
				for(i = 0; i < (sizeof(FDI->argsExplanation) / sizeof((FDI->argsExplanation)[0])); i++) {
					if((FDI->argsExplanation)[i] == NULL) {
						(FDI->argsExplanation)[i] = argsExplanationBuf;
						break;
					}
				}
				argsExplanationBuf = NULL;

				printf("%s", (FDI->argsExplanation)[i]); // REMOVE LATER
			}
			if(ret == NULL) {
				break;
			}
		}

		if((keyword = strcasestr(lineBuf, "Return:")) != NULL) {
			printf("Return\n"); // REMOVE LATER

			char* ret;
			while((ret = fgets(lineBuf, sizeof(lineBuf), file)) != NULL) {
				if((keyword = strcasestr(lineBuf, "--> ")) == NULL) {
					break;
				}

				if((keyword = strcasestr(lineBuf, "Success")) != NULL) {
					keyword = strcasestr(keyword, "--> ");
					keyword = keyword + 4;
					char* successBuf = (char*) malloc(sizeof(char) * (strlen(keyword) + 1));
					if(successBuf == NULL) {
						fprintf(stderr, "Failed to malloc() for successBuf\n");
						readingFileStatus = -1;
						ret = NULL;
						break;
					}
					strcpy(successBuf, keyword);

					FDI->retSuccess = successBuf;
					successBuf = NULL;

					printf("\tSuccess = %s", FDI->retSuccess); // REMOVE LATER
				} else if((keyword = strcasestr(lineBuf, "Error")) != NULL) {
					keyword = strcasestr(keyword, "--> ");
					keyword = keyword + 4;
					// char errorBuf[strlen(keyword) + 1];
					char* errorBuf = (char*) malloc(sizeof(char) * (strlen(keyword) + 1));
					if(errorBuf == NULL) {
						fprintf(stderr, "Failed to malloc() for errorBuf\n");
						readingFileStatus = -1;
						ret = NULL;
						break;
					}
					strcpy(errorBuf, keyword);

					FDI->retError = errorBuf;
					errorBuf = NULL;

					printf("\tError = %s", FDI->retError); // REMOVE LATER
				}
			}
			if(ret == NULL) {
				break;
			}
		}

		if((keyword = strcasestr(lineBuf, "Note: ")) != NULL) {
			keyword = keyword + 6;
			if(*(keyword) == '\n' || *(keyword) == '\0') {
				continue;
			}

			char* notePtr = (char*) malloc(sizeof(char) * (strlen(keyword) + 1));
			if(notePtr == NULL) {
				fprintf(stderr, "Failed to malloc() for notePtr\n");
				readingFileStatus = -1;
				break;
			}

			strcpy(notePtr, keyword);
			FDI->note = notePtr;
			notePtr = NULL;

			printf("Note = %s", FDI->note); // REMOVE LATER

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

			char* funcDeclarationBuf = (char*) malloc(sizeof(char) * (strlen(lineBuf) + 1));
			if(funcDeclarationBuf == NULL) {
				fprintf(stderr, "Failed to malloc() for funcDeclarationBuf\n");
				readingFileStatus = -1;
				break;
			}

			if(*(lineEnder + 1) != '\n' || *(lineEnder + 1) != '\0') {
				*(lineEnder + 1) = '\n';
				*(lineEnder + 2) = '\0';
			}
			lineEnder = NULL;

			strcpy(funcDeclarationBuf, lineBuf);
			FDI->funcDeclaration = funcDeclarationBuf;
			funcDeclarationBuf = NULL;
			printf("%s\n", FDI->funcDeclaration); // REMOVE LATER
			isComment = false;
		}
	}

	if(fclose(file) != 0) {
		fprintf(stderr, "Failed to fclose() --> %s\n", pathOfFile);
		return -1;
	}

	return readingFileStatus;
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
