#include "parseFile.h"

/*
 * Explanation: creates a new FuncDocInfo struct with only the relativeFilePath filled in
 *
 * Arguments:
 * 	(pathOfFile) --> char pointer of the relative file path
 *
 * Return:
 *	Success --> FuncDocInfo pointer
 *	Error	--> NULL
*/
FuncDocInfo* createFDI(char* pathOfFile) {
	FuncDocInfo* FDI = (FuncDocInfo*) malloc(sizeof(FuncDocInfo));
	if(FDI == NULL) {
		fprintf(stderr, "Failed to malloc() for FuncDocInfo*\n");
		return NULL;
	}

	FDI->explanation = NULL;
	for(int i = 0; i < (sizeof(FDI->args) / sizeof((FDI->args)[0])); i++) {
		(FDI->args)[i] = NULL;
	}
	for(int i = 0;
	    i < (sizeof(FDI->argsExplanation) / sizeof((FDI->argsExplanation)[0]));
	    i++) {
		(FDI->argsExplanation)[i] = NULL;
	}
	FDI->retSuccess = NULL;
	FDI->retError = NULL;
	FDI->note = NULL;
	FDI->funcDeclaration = NULL;
	FDI->relativeFilePath = pathOfFile;

	return FDI;
}

/*
 * Explanation: breaks down the functions comments in file to FuncDocInfo structs and enqueues them
 *
 * Arguments:
 * 	(arg) --> pointer to ParseFileArgs struct
 *
 * Return:
 *	Success --> arg
 *	Error	--> NULL
*/
void* parseFile(void* arg) {
	// catching passed variables
	char* pathOfFile = ((ParseFileArgs*) arg)->pathOfFile;
	QUEUE* jobQ = ((ParseFileArgs*) arg)->jobQ;

	// creating queue that holds parse file info
	QUEUE* queue = createQ();

	// opening the file to be parsed
	FILE* file;
	if((file = fopen(pathOfFile, "r")) == NULL) {
		fprintf(stderr, "Failed to fopen() --> %s\n", pathOfFile);
		return NULL;
	}

	// parsing the file
	char lineBuf[1024];
	FuncDocInfo* FDI = NULL;
	bool isComment = false;
	void* readingFileStatus = arg;
	while(fgets(lineBuf, sizeof(lineBuf), file) != NULL) {
		// checks if at function comment block
		if(lineBuf[0] == '/' && lineBuf[1] == '*') {
			FDI = createFDI(pathOfFile);
			if(FDI == NULL) {
				readingFileStatus = NULL;
				break;
			}

			isComment = true;
		}

		if(isComment == false) {
			continue;
		}

		// parses explanation
		char* keyword;
		if((keyword = strcasestr(lineBuf, "Explanation: ")) != NULL) {
			keyword = keyword + 13;
			if(*(keyword) == '\n' || *(keyword) == '\0') {
				continue;
			}

			char* explainPtr = (char*) malloc(sizeof(char) * (strlen(keyword) + 1));
			if(explainPtr == NULL) {
				fprintf(stderr, "Failed to malloc() for explainPtr\n");
				readingFileStatus = NULL;
				break;
			}

			strcpy(explainPtr, keyword);
			FDI->explanation = explainPtr;
			explainPtr = NULL;

			continue;
		}

		// parses arguments
		if((keyword = strcasestr(lineBuf, "Arguments:")) != NULL ||
		   (keyword = strcasestr(lineBuf, "Argument:")) != NULL)
		{
			char* ret;
			while((ret = fgets(lineBuf, sizeof(lineBuf), file)) != NULL) {
				if((keyword = strcasestr(lineBuf, "(")) == NULL) {
					break;
				}

				if(strcasestr(keyword, ") --> ") == NULL) {
					break;
				}

				keyword++;
				char* argsBuf = (char*) malloc(sizeof(char) * (strlen(lineBuf) + 1));
				if(argsBuf == NULL) {
					fprintf(stderr, "Failed to malloc() for argsBuf\n");
					readingFileStatus = NULL;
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

				keyword = strcasestr(keyword, ">");
				char* argsExplanationBuf = (char*) malloc(sizeof(char) * (strlen(lineBuf) + 1));
				if(argsExplanationBuf == NULL) {
					fprintf(stderr, "Failed to malloc() for argsExplanationBuf\n");
					readingFileStatus = NULL;
					ret = NULL;
					break;
				}
				strcpy(argsExplanationBuf, keyword + 2);
				for(i = 0;
				    i < (sizeof(FDI->argsExplanation) / sizeof((FDI->argsExplanation)[0]));
				    i++) {
					if((FDI->argsExplanation)[i] == NULL) {
						(FDI->argsExplanation)[i] = argsExplanationBuf;
						break;
					}
				}
				argsExplanationBuf = NULL;
			}
			if(ret == NULL) {
				break;
			}
		}

		// parse return values
		if((keyword = strcasestr(lineBuf, "Return:")) != NULL) {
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
						readingFileStatus = NULL;
						ret = NULL;
						break;
					}
					strcpy(successBuf, keyword);

					FDI->retSuccess = successBuf;
					successBuf = NULL;
				} else if((keyword = strcasestr(lineBuf, "Error")) != NULL) {
					keyword = strcasestr(keyword, "--> ");
					keyword = keyword + 4;
					// char errorBuf[strlen(keyword) + 1];
					char* errorBuf = (char*) malloc(sizeof(char) * (strlen(keyword) + 1));
					if(errorBuf == NULL) {
						fprintf(stderr, "Failed to malloc() for errorBuf\n");
						readingFileStatus = NULL;
						ret = NULL;
						break;
					}
					strcpy(errorBuf, keyword);

					FDI->retError = errorBuf;
					errorBuf = NULL;
				}
			}
			if(ret == NULL) {
				break;
			}
		}

		// parse note
		if((keyword = strcasestr(lineBuf, "Note: ")) != NULL) {
			keyword = keyword + 6;
			if(*(keyword) == '\n' || *(keyword) == '\0') {
				continue;
			}

			char* notePtr = (char*) malloc(sizeof(char) * (strlen(keyword) + 1));
			if(notePtr == NULL) {
				fprintf(stderr, "Failed to malloc() for notePtr\n");
				readingFileStatus = NULL;
				break;
			}

			strcpy(notePtr, keyword);
			FDI->note = notePtr;
			notePtr = NULL;

			continue;
		}

		// handles end of comment block
		if(strstr(lineBuf, "*/") != NULL) {
			// parses function declaration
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
				readingFileStatus = NULL;
				break;
			}

			if(*(lineEnder + 1) != '\0') {
				*(lineEnder + 1) = '\0';
			}
			lineEnder = NULL;

			strcpy(funcDeclarationBuf, lineBuf);
			FDI->funcDeclaration = funcDeclarationBuf;
			funcDeclarationBuf = NULL;

			// puts parsed function information in the created queue
			if(enqueue(queue, FDI) == -1) {
				break;
			}
			FDI = NULL;

			// ends comment block
			isComment = false;
		}
	}

	// closes file
	if(fclose(file) != 0) {
		fprintf(stderr, "Failed to fclose() --> %s\n", pathOfFile);
		return NULL;
	}

	// returns NULL if error
	if(readingFileStatus == NULL) {
		return readingFileStatus;
	}

	// puts locally created queue in job queue
	if(!isQEmpty(queue)) {
		enqueue(jobQ, queue);
	} else {
		FDI = createFDI(pathOfFile);
		if(FDI == NULL) {
			return NULL;
		}

		if(enqueue(queue, FDI) == -1) {
			return NULL;
		}

		if(enqueue(jobQ, queue) == -1) {
			return NULL;
		}
	}

	return readingFileStatus;
}
