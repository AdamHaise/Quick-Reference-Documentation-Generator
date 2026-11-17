#include "getFiles.h"
#include "FuncDocInfo.h"
#include "parseFile.h"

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
		QUEUE* parseFileQ = createQ();
		if(parseFileQ == NULL) { return 1; }
		ParseFileArgs PFA = { file, parseFileQ }; // might need to allocate this to the heap
		pthread_t reader;
		if(pthread_create(&reader, NULL, parseFile, &PFA) != 0) { return 1; }
		void* readerRet;
		if(pthread_join(reader, &readerRet) != 0 || readerRet == NULL) { return 1; }
		FuncDocInfo* temp;
		while((temp = (FuncDocInfo*) dequeue(parseFileQ)) != NULL) {
			if(temp->explanation != NULL) {
				printf("Explanation = %s", temp->explanation);
				free(temp->explanation);
				temp->explanation = NULL;
			}

			if(temp->args[0] != NULL && temp->argsExplanation[0] != NULL) {
				printf("Arguments =\n");
			}
			for(int i = 0; i < 20; i++) {
				if(temp->args[i] == NULL || temp->argsExplanation[i] == NULL) {
					break;
				}
				printf("\t(%s) --> %s", temp->args[i], temp->argsExplanation[i]);
			}
			for(int i = 0; i < 20; i++) {
				if(temp->args[i] == NULL || temp->argsExplanation[i] == NULL) {
					break;
				}
				free(temp->args[i]);
				temp->args[i] = NULL;
				free(temp->argsExplanation[i]);
				temp->argsExplanation[i] = NULL;
			}

			if(temp->retSuccess != NULL) {
				printf("Return success = %s", temp->retSuccess);
				free(temp->retSuccess);
				temp->retSuccess = NULL;
			}

			if(temp->retError != NULL) {
				printf("Return error = %s", temp->retError);
				free(temp->retError);
				temp->retError = NULL;
			}

			if(temp->note != NULL) {
				printf("Note = %s", temp->note);
				free(temp->note);
				temp->note = NULL;
			}

			if(temp->funcDeclaration != NULL) {
				printf("funcDeclaration = %s", temp->funcDeclaration);
				free(temp->funcDeclaration);
				temp->funcDeclaration = NULL;
			}

			if(temp->relativeFilePath != NULL) {
				printf("relativeFilePath = %s\n", temp->relativeFilePath);
			}

			free(temp);
			temp = NULL;

			printf("\n");
		}
		free(file);
		file = NULL;
		free_queue(parseFileQ);
		parseFileQ = NULL;
		printf("=======================================================================\n");
		testCount++;
	}
	printf("\nnumber of files: %d\n", testCount);

	free_stack(&files);

	return 0;
}
