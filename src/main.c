#include "getFiles.h"
#include "FuncDocInfo.h"
#include "parseFile.h"
#include "writers.h"

int main() {
	// Directory traversal
	STACK files = NULL;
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

	// getting the number of files to be processed
	int fileCount = get_stack_size(&files);

	// creating job queue
	QUEUE* jobQ = createQ();

	// starting writer handler
	WriterHandlerArgs* WHA = (WriterHandlerArgs*) malloc(sizeof(WriterHandlerArgs));
	if(WHA == NULL) {
		return 1;
	}
	WHA->jobQ = jobQ;
	WHA->fileCount = fileCount;

	pthread_t writerHandlerThread;
	if(pthread_create(&writerHandlerThread, NULL, writerHandler, WHA) != 0) { return 1; }

	// creating the readers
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

		file = NULL;

		if(pthread_create(&readers[index], NULL, parseFile, PFA) != 0) { return 1; }

		index++;
	}

	// cleaning up threads and data structures
	for(int i = 0; i < fileCount; i++) {
		void* readerRet;
		if(pthread_join(readers[i], &readerRet) != 0 || readerRet == NULL) { return 1; }
		free(readerRet);
	}

	if(pthread_join(writerHandlerThread, NULL) != 0) { return 1; }
	free(WHA);
	WHA = NULL;

	free(readers);
	readers = NULL;
	free_stack(&files);
	files = NULL;
	free_queue(jobQ);
	jobQ = NULL;

	return 0;
}
