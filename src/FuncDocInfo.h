#ifndef FUNCDOCINFO_H
#define FUNCDOCINFO_H

// FuncDocInfo Struct
typedef struct {
	char* explanation;
	char** args;
	char** argsExplanation;
	int argsLength;
	char* retSuccess;
	char* retError;
	char* note;
	char* funcDeclaration;
	char* relativeFilePath;
} FuncDocInfo;

#endif
