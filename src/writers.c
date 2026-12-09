#include "writers.h"

static void* QuickDocWriter(void* arg) {
	WriterArgs* WA = (WriterArgs*) arg;
	//printf(
	//	"\nQuick Writer:"
	//	"WA->PIPE = %p\n"
	//	"*(WA->PIPE) = %p\n"
	//	"WA->LOCK = %p\n"
	//	"WA->BARRIER = %p\n\n",
	//	WA->PIPE,
	//	*(WA->PIPE),
	//	WA->LOCK,
	//	WA->BARRIER
	//);

	pthread_mutex_lock(WA->LOCK);

	while(*(WA->PIPE) != NULL) {
		pthread_barrier_wait(WA->BARRIER);

		//handle data in pipe
		FuncDocInfo* curr = (FuncDocInfo*) *(WA->PIPE);
		if(curr->explanation != NULL) {
			printf("Explanation = %s\n", curr->explanation); // REMOVE LATER
		}

		pthread_mutex_unlock(WA->LOCK);

		pthread_barrier_wait(WA->BARRIER);

		pthread_mutex_lock(WA->LOCK);
	}

	return NULL;
}

static void* FullDocWriter(void* arg) {
	WriterArgs* WA = (WriterArgs*) arg;
	//printf(
	//	"\nFull Writer:"
	//	"WA->PIPE = %p\n"
	//	"*(WA->PIPE) = %p\n"
	//	"WA->LOCK = %p\n"
	//	"WA->BARRIER = %p\n\n",
	//	WA->PIPE,
	//	*(WA->PIPE),
	//	WA->LOCK,
	//	WA->BARRIER
	//);

	pthread_mutex_lock(WA->LOCK);

	while(*(WA->PIPE) != NULL) {
		pthread_barrier_wait(WA->BARRIER);

		//handle data in pipe

		pthread_mutex_unlock(WA->LOCK);

		pthread_barrier_wait(WA->BARRIER);

		pthread_mutex_lock(WA->LOCK);
	}

	return NULL;
}

static void FuncDocInfo_Cleaner(FuncDocInfo* FDI) {
	if(FDI->explanation != NULL) {
		//printf("Explanation = %s\n", FDI->explanation); // REMOVE LATER
		free(FDI->explanation);
		FDI->explanation = NULL;
	}

	for(int i = 0; i < 20; i++) {
		if(FDI->args[i] == NULL || FDI->argsExplanation[i] == NULL) {
			break;
		}
		free(FDI->args[i]);
		FDI->args[i] = NULL;
		free(FDI->argsExplanation[i]);
		FDI->argsExplanation[i] = NULL;
	}

	if(FDI->retSuccess != NULL) {
		free(FDI->retSuccess);
		FDI->retSuccess = NULL;
	}

	if(FDI->retError != NULL) {
		free(FDI->retError);
		FDI->retError = NULL;
	}

	if(FDI->note != NULL) {
		free(FDI->note);
		FDI->note = NULL;
	}

	if(FDI->funcDeclaration != NULL) {
		free(FDI->funcDeclaration);
		FDI->funcDeclaration = NULL;
	}

	free(FDI);
	FDI = NULL;
}

void* writerHandler(void* arg) {
	QUEUE* jobQ = ((WriterHandlerArgs*) arg)->jobQ;
	int fileCount = ((WriterHandlerArgs*) arg)->fileCount;

	// QUICK and FULL doc file checking/creation
	if(mkdir("./Quick-Reference-Documentation", 0775) == -1 && errno != EEXIST) {
		return NULL;
	}

	if(access("./Quick-Reference-Documentation/Quick_Doc.txt", F_OK) == -1) {
		FILE* fptr;
		// close newly created file if there wasn't an error
		if((fptr = fopen("./Quick-Reference-Documentation/Quick_Doc.txt", "w")) != NULL) {
			fclose(fptr);
			fptr = NULL;
		} else {
			// there was an error opening the file
			return NULL;
		}
	}

	if(access("./Quick-Reference-Documentation/Full_Doc.txt", F_OK) == -1) {
		FILE* fptr;
		// close newly created file if there wasn't an error
		if((fptr = fopen("./Quick-Reference-Documentation/Full_Doc.txt", "w")) != NULL) {
			fclose(fptr);
			fptr = NULL;
		} else {
			// there was an error opening the file
			return NULL;
		}
	}

	// creating thread controls
	pthread_mutex_t QUICK_LOCK;
	pthread_mutex_t FULL_LOCK;
	pthread_barrier_t BARRIER;

	pthread_mutex_init(&QUICK_LOCK, NULL);
	pthread_mutex_init(&FULL_LOCK, NULL);
	pthread_barrier_init(&BARRIER, NULL, 3);

	// creating args for writers
	FuncDocInfo** AddrForPipe = (FuncDocInfo**) malloc(sizeof(FuncDocInfo*));
	if(AddrForPipe == NULL) {
		pthread_mutex_destroy(&QUICK_LOCK);
		pthread_mutex_destroy(&FULL_LOCK);
		pthread_barrier_destroy(&BARRIER);
		return NULL;
	}
	*AddrForPipe = NULL;

	WriterArgs* QUICK_WA = (WriterArgs*) malloc(sizeof(WriterArgs));
	if(QUICK_WA == NULL) {
		free(AddrForPipe);
		AddrForPipe = NULL;
		pthread_mutex_destroy(&QUICK_LOCK);
		pthread_mutex_destroy(&FULL_LOCK);
		pthread_barrier_destroy(&BARRIER);
		return NULL;
	}

	WriterArgs* FULL_WA = (WriterArgs*) malloc(sizeof(WriterArgs));
	if(FULL_WA == NULL) {
		free(AddrForPipe);
		AddrForPipe = NULL;
		free(QUICK_WA);
		QUICK_WA = NULL;
		pthread_mutex_destroy(&QUICK_LOCK);
		pthread_mutex_destroy(&FULL_LOCK);
		pthread_barrier_destroy(&BARRIER);
		return NULL;
	}

	//printf("\n\nWriter Handler:\n");
	//printf("AddrForPipe = %p\n*AddrForPipe = %p\n", AddrForPipe, *AddrForPipe);
	//printf("&QUICK_LOCK = %p\n", &QUICK_LOCK);
	//printf("&FULL_LOCK = %p\n", &FULL_LOCK);
	//printf("&BARRIER = %p\n\n\n", &BARRIER);

	QUICK_WA->PIPE = AddrForPipe;
	QUICK_WA->LOCK = &QUICK_LOCK;
	QUICK_WA->BARRIER = &BARRIER;

	FULL_WA->PIPE = AddrForPipe;
	FULL_WA->LOCK = &FULL_LOCK;
	FULL_WA->BARRIER = &BARRIER;

	// Locking mutexes
	pthread_mutex_lock(&QUICK_LOCK);
	pthread_mutex_lock(&FULL_LOCK);

	// starting writers
	pthread_t QUICK_Writer;
	pthread_t FULL_Writer;
	if(pthread_create(&QUICK_Writer, NULL, QuickDocWriter, QUICK_WA) != 0) {
		free(AddrForPipe);
		AddrForPipe = NULL;
		free(QUICK_WA);
		QUICK_WA = NULL;
		free(FULL_WA);
		FULL_WA = NULL;
		pthread_mutex_destroy(&QUICK_LOCK);
		pthread_mutex_destroy(&FULL_LOCK);
		pthread_barrier_destroy(&BARRIER);
		return NULL;
	}

	if(pthread_create(&FULL_Writer, NULL, FullDocWriter, FULL_WA) != 0) {
		free(AddrForPipe);
		AddrForPipe = NULL;
		free(QUICK_WA);
		QUICK_WA = NULL;
		free(FULL_WA);
		FULL_WA = NULL;
		pthread_mutex_destroy(&QUICK_LOCK);
		pthread_mutex_destroy(&FULL_LOCK);
		pthread_barrier_destroy(&BARRIER);
		return NULL;
	}

	// job processing
	printf("dequeueing jobs:\n");
	char* file = NULL;
	for(int i = 0; i < fileCount; i++) {
		printf("=======================================================================\n\n");

		QUEUE* job = NULL;
		if((job = (QUEUE*) blocking_dequeue(jobQ)) == NULL) { break; }

		FuncDocInfo* temp;
		while((temp = (FuncDocInfo*) dequeue(job)) != NULL) {
			// grabing the relative file path char* to free after the job is done
			if(temp->relativeFilePath != NULL) {
				file = temp->relativeFilePath;
			}

			// puts current FuncDocInfo pointer in pipe for writers
			*AddrForPipe = temp;

			// handling atomic logic for writers
			pthread_mutex_unlock(&QUICK_LOCK);
			pthread_mutex_unlock(&FULL_LOCK);

			pthread_barrier_wait(&BARRIER);

			pthread_mutex_lock(&QUICK_LOCK);
			pthread_mutex_lock(&FULL_LOCK);

			pthread_barrier_wait(&BARRIER);

			// cleaning up current FuncDocInfo struct
			FuncDocInfo_Cleaner(temp);
		}

		printf("relativeFilePath = %s\n\n", file); // REMOVE LATER
		free(file);
		file = NULL;
		free_queue(job);
		job = NULL;

	}

	printf("=======================================================================\n");
	printf("\nnumber of files: %d\n", fileCount);

	// clean up
	*AddrForPipe = NULL;
	pthread_mutex_unlock(&QUICK_LOCK);
	pthread_mutex_unlock(&FULL_LOCK);
	pthread_join(QUICK_Writer, NULL);
	pthread_join(FULL_Writer, NULL);

	free(AddrForPipe);
	AddrForPipe = NULL;
	free(QUICK_WA);
	QUICK_WA = NULL;
	free(FULL_WA);
	FULL_WA = NULL;
	pthread_mutex_destroy(&QUICK_LOCK);
	pthread_mutex_destroy(&FULL_LOCK);
	pthread_barrier_destroy(&BARRIER);

	return NULL;
}
