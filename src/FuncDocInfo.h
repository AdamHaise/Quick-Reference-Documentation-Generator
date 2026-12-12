#ifndef FUNCDOCINFO_H
#define FUNCDOCINFO_H

// FuncDocInfo Struct
typedef struct {
	char* explanation;
	char* args[20];
	char* argsExplanation[20];
	char* retSuccess;
	char* retError;
	char* note;
	char* funcDeclaration;
	char* relativeFilePath;
} FuncDocInfo;

#endif
