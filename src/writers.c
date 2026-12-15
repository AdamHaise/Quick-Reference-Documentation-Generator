#include "writers.h"

/*
 * Explanation: writer thread function that writes to the quick doc
 *
 * Arguments:
 * 	(arg) --> pointer to passed WriterArgs struct
 *
 * Return:
 *	Success --> NULL
*/
static void* QuickDocWriter(void* arg) {
	WriterArgs* WA = (WriterArgs*) arg;

	// gets lock from writer handler
	pthread_mutex_lock(WA->LOCK);

	while(*(WA->PIPE) != NULL) {
		pthread_barrier_wait(WA->BARRIER);

		//handles data in pipe and puts it in the file
		FuncDocInfo* curr = (FuncDocInfo*) *(WA->PIPE);
		if(curr->funcDeclaration != NULL && curr->relativeFilePath != NULL) {
			fprintf(
				WA->file,
				"%-80s --> %s\n",
				curr->funcDeclaration,
				curr->relativeFilePath
			);
		}

		// handling atomic logic for threads
		pthread_mutex_unlock(WA->LOCK);

		pthread_barrier_wait(WA->BARRIER);

		pthread_mutex_lock(WA->LOCK);
	}

	return NULL;
}

/*
 * Explanation: writer thread function that writes to the full doc
 *
 * Arguments:
 * 	(arg) --> pointer to passed WriterArgs struct
 *
 * Return:
 *	Success --> NULL
*/
static void* FullDocWriter(void* arg) {
	WriterArgs* WA = (WriterArgs*) arg;

	// gets lock from writer handler
	pthread_mutex_lock(WA->LOCK);

	while(*(WA->PIPE) != NULL) {
		pthread_barrier_wait(WA->BARRIER);

		//handles data in pipe and puts it in the file
		FuncDocInfo* curr = (FuncDocInfo*) *(WA->PIPE);
		if(curr->funcDeclaration != NULL) {
			fprintf(WA->file, "%s\n", curr->funcDeclaration);

			if(curr->explanation != NULL) {
				fprintf(WA->file, "\tExplanation: %s", curr->explanation);
			}

			if(curr->args != NULL && curr->argsExplanation != NULL) {
				fprintf(WA->file, "\tArgument(s):\n");
				for(int i = 0; i < curr->argsLength; i++) {
					if(curr->args[i] == NULL || curr->argsExplanation[i] == NULL) {
						break;
					}
					fprintf(
						WA->file,
						"\t\t(%s) --> %s",
						curr->args[i],
						curr->argsExplanation[i]
					);
				}
			}

			if(curr->retSuccess != NULL) {
				fprintf(WA->file, "\tSuccess return: %s", curr->retSuccess);
			}

			if(curr->retError != NULL) {
				fprintf(WA->file, "\tError return: %s", curr->retError);
			}

			if(curr->note != NULL) {
				fprintf(WA->file, "\tNote: %s", curr->note);
			}

			if(curr->relativeFilePath != NULL) {
				fprintf(WA->file, "\tRelative file path: %s\n", curr->relativeFilePath);
			}

			fprintf(WA->file, "\n");
		}

		// handling atomic logic for threads
		pthread_mutex_unlock(WA->LOCK);

		pthread_barrier_wait(WA->BARRIER);

		pthread_mutex_lock(WA->LOCK);
	}

	return NULL;
}

/*
 * Explanation: cleans the passed FuncDocInfo pointer
 *
 * Arguments:
 * 	(FDI) --> pointer to passed FuncDocInfo struct
*/
static void FuncDocInfo_Cleaner(FuncDocInfo* FDI) {
	if(FDI->explanation != NULL) {
		free(FDI->explanation);
		FDI->explanation = NULL;
	}

	if(FDI->args != NULL && FDI->argsExplanation != NULL) {
		for(int i = 0; i < FDI->argsLength; i++) {
			if(FDI->args[i] == NULL || FDI->argsExplanation[i] == NULL) {
				break;
			}
			free(FDI->args[i]);
			FDI->args[i] = NULL;
			free(FDI->argsExplanation[i]);
			FDI->argsExplanation[i] = NULL;
		}
		free(FDI->args);
		FDI->args = NULL;
		free(FDI->argsExplanation);
		FDI->argsExplanation = NULL;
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

/*
 * Explanation: handles variable clean up for the writer handler function
 *
 * Arguments:
 * 	(QUICK_FILE) --> pointer to file pointer
 * 	(FULL_FILE) --> pointer to file pointer
 * 	(AddrForPipe) --> pointer to FuncDocInfo double pointer
 * 	(QUICK_WA) --> pointer to WriterArgs pointer
 * 	(FULL_WA) --> pointer to WriterArgs pointer
 * 	(QUICK_LOCK) --> pointer to pthread_mutex_t variable
 * 	(FULL_LOCK) --> pointer to pthread_mutex_t variable
 * 	(BARRIER) --> pointer to pthread_barrier_t variable
 *
 * Note: need to make sure that the mutex locks are unlocked before calling this function to clean them up
*/
static void writerHandler_cleaner(FILE** QUICK_FILE, FILE** FULL_FILE, FuncDocInfo*** AddrForPipe, WriterArgs** QUICK_WA, WriterArgs** FULL_WA, pthread_mutex_t* QUICK_LOCK, pthread_mutex_t* FULL_LOCK, pthread_barrier_t* BARRIER) {
	// closing the files
	if(QUICK_FILE != NULL && *QUICK_FILE != NULL) {
		fclose(*QUICK_FILE);
		*QUICK_FILE = NULL;
	}

	if(FULL_FILE != NULL && *FULL_FILE != NULL) {
		fclose(*FULL_FILE);
		*FULL_FILE = NULL;
	}

	// freeing the pipe itself
	if(AddrForPipe != NULL) {
		free(*AddrForPipe);
		*AddrForPipe = NULL;
	}

	// freeing the writer arg structs
	if(QUICK_WA != NULL) {
		free(*QUICK_WA);
		*QUICK_WA = NULL;
	}

	if(FULL_WA != NULL) {
		free(*FULL_WA);
		*FULL_WA = NULL;
	}

	// destroying the pthread logic variables
	if(QUICK_LOCK != NULL) {
		pthread_mutex_destroy(QUICK_LOCK);
	}

	if(FULL_LOCK != NULL) {
		pthread_mutex_destroy(FULL_LOCK);
	}

	if(BARRIER != NULL) {
		pthread_barrier_destroy(BARRIER);
	}
}

/*
 * Explanation: writer handler thread function that manages the writer threads
 *
 * Arguments:
 * 	(arg) --> pointer to passed WriterHandlerArgs struct
 *
 * Return:
 *	Success --> NULL
*/
void* writerHandler(void* arg) {
	QUEUE* jobQ = ((WriterHandlerArgs*) arg)->jobQ;
	int fileCount = ((WriterHandlerArgs*) arg)->fileCount;

	// QUICK and FULL doc file checking/creation
	if(mkdir("./Quick-Reference-Documentation", 0775) == -1 && errno != EEXIST) {
		return NULL;
	}

	FILE* QUICK_FILE = fopen("./Quick-Reference-Documentation/Quick_Doc.txt", "w");
	if(QUICK_FILE == NULL) {
		return NULL;
	}

	FILE* FULL_FILE = fopen("./Quick-Reference-Documentation/Full_Doc.txt", "w");
	if(FULL_FILE == NULL) {
		writerHandler_cleaner(&QUICK_FILE, NULL, NULL, NULL,
				      NULL, NULL, NULL, NULL);
		return NULL;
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
		writerHandler_cleaner(&QUICK_FILE, &FULL_FILE, NULL, NULL,
				      NULL, &QUICK_LOCK, &FULL_LOCK, &BARRIER);
		return NULL;
	}
	*AddrForPipe = NULL;

	WriterArgs* QUICK_WA = (WriterArgs*) malloc(sizeof(WriterArgs));
	if(QUICK_WA == NULL) {
		writerHandler_cleaner(&QUICK_FILE, &FULL_FILE, &AddrForPipe, NULL,
				      NULL, &QUICK_LOCK, &FULL_LOCK, &BARRIER);
		return NULL;
	}

	WriterArgs* FULL_WA = (WriterArgs*) malloc(sizeof(WriterArgs));
	if(FULL_WA == NULL) {
		writerHandler_cleaner(&QUICK_FILE, &FULL_FILE, &AddrForPipe, &QUICK_WA,
				      NULL, &QUICK_LOCK, &FULL_LOCK, &BARRIER);
		return NULL;
	}

	QUICK_WA->PIPE = AddrForPipe;
	QUICK_WA->file = QUICK_FILE;
	QUICK_WA->LOCK = &QUICK_LOCK;
	QUICK_WA->BARRIER = &BARRIER;

	FULL_WA->PIPE = AddrForPipe;
	FULL_WA->file = FULL_FILE;
	FULL_WA->LOCK = &FULL_LOCK;
	FULL_WA->BARRIER = &BARRIER;

	// Locking mutexes
	pthread_mutex_lock(&QUICK_LOCK);
	pthread_mutex_lock(&FULL_LOCK);

	// starting writers
	pthread_t QUICK_Writer;
	pthread_t FULL_Writer;
	if(pthread_create(&QUICK_Writer, NULL, QuickDocWriter, QUICK_WA) != 0) {
		pthread_mutex_unlock(&QUICK_LOCK);
		pthread_mutex_unlock(&FULL_LOCK);
		writerHandler_cleaner(&QUICK_FILE, &FULL_FILE, &AddrForPipe, &QUICK_WA,
				      &FULL_WA, &QUICK_LOCK, &FULL_LOCK, &BARRIER);
		return NULL;
	}

	if(pthread_create(&FULL_Writer, NULL, FullDocWriter, FULL_WA) != 0) {
		pthread_mutex_unlock(&QUICK_LOCK);
		pthread_mutex_unlock(&FULL_LOCK);
		writerHandler_cleaner(&QUICK_FILE, &FULL_FILE, &AddrForPipe, &QUICK_WA,
				      &FULL_WA, &QUICK_LOCK, &FULL_LOCK, &BARRIER);
		return NULL;
	}

	// job processing
	printf("Processing Files:\n");
	char* file = NULL;
	for(int i = 0; i < fileCount; i++) {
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

		printf("[DONE] --> %s\n", file); // REMOVE LATER
		free(file);
		file = NULL;
		free_queue(job);
		job = NULL;

	}

	printf("\nFinished Making Documentation For %d Files\n", fileCount);

	// clean up
	*AddrForPipe = NULL;
	pthread_mutex_unlock(&QUICK_LOCK);
	pthread_mutex_unlock(&FULL_LOCK);
	pthread_join(QUICK_Writer, NULL);
	pthread_join(FULL_Writer, NULL);

	writerHandler_cleaner(&QUICK_FILE, &FULL_FILE, &AddrForPipe, &QUICK_WA,
			      &FULL_WA, &QUICK_LOCK, &FULL_LOCK, &BARRIER);

	return NULL;
}
