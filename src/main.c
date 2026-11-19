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
	int fileCount = get_stack_size(&files);

	QUEUE* jobQ = createQ();
	pthread_t* readers = (pthread_t*) malloc(sizeof(pthread_t) * fileCount);
	if(readers == NULL) {
		return 1;
	}
	char* file;
	int index = 0;
	while((file = (char*) pop_stack(&files)) != NULL) {
		ParseFileArgs* PFA = (ParseFileArgs*) malloc(sizeof(ParseFileArgs));
		PFA->pathOfFile = file;
		PFA->jobQ = jobQ;

		printf("%s\n", file);
		file = NULL;

		if(pthread_create(&readers[index], NULL, parseFile, PFA) != 0) { return 1; }

		index++;
	}

	printf("\ndequeueing jobs:\n");
	for(int i = 0; i < fileCount; i++) {
		printf("=======================================================================\n\n");

		QUEUE* job = NULL;
		if((job = (QUEUE*) blocking_dequeue(jobQ)) == NULL) { break; }

		FuncDocInfo* temp;
		while((temp = (FuncDocInfo*) dequeue(job)) != NULL) {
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
				file = temp->relativeFilePath;
			}

			free(temp);
			temp = NULL;

			printf("\n");
		}

		free(file);
		file = NULL;
		free_queue(job);
		job = NULL;

	}

	printf("=======================================================================\n");
	printf("\nnumber of files: %d\n", fileCount);

	for(int i = 0; i < fileCount; i++) {
		void* readerRet;
		if(pthread_join(readers[i], &readerRet) != 0 || readerRet == NULL) { return 1; }
		free(readerRet);
	}

	free(readers);
	readers = NULL;
	free_stack(&files);
	files = NULL;
	free_queue(jobQ);
	jobQ = NULL;

	return 0;
}
