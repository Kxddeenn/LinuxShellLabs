#include <stdio.h>
#include <unistd.h>
#include <stdlib.h>
#include <string.h>
#include <dirent.h>
#include <sys/types.h>
#include <pwd.h>
#include <ctype.h>
#include <sys/wait.h>
#include <sys/stat.h>

//+
// File:	shell.c
//
// Pupose:	This program implements a simple shell program. It does not start
//		processes at this point in time. However, it will change directory
//		and list the contents of the current directory.
//
//		The commands are:
//		   cd name -> change to directory name, print an error if the directory doesn't exist.
//		              If there is no parameter, then change to the home directory.
//		   ls -> list the entries in the current directory.
//			      If no arguments, then ignores entries starting with .
//			      If -a then all entries
//		   pwd -> print the current directory.
//		   exit -> exit the shell (default exit value 0)
//				any argument must be numeric and is the exit value
//
//		if the command is not recognized the shell attempts to execute
//      a program from the current directory. If the command is not found,
//      the  the program prints an error.
//-

#define CMD_BUFFSIZE 1024
#define MAXARGS 10

int splitCommandLine(char * commandBuffer, char* args[], int maxargs);
int doInternalCommand(char * args[], int nargs);
int doExternalCommand(char * args[], int nargs);
int filterArgs(const struct dirent* d);
int doProgram(char * args[], int nargs);

//+
// Function:	main
//
// Purpose:	The main function. Contains the read
//		eval print loop for the shell.
//
// Parameters:	(none)
//
// Returns:	integer (exit status of shell)
//-

int main() {

    char commandBuffer[CMD_BUFFSIZE];
    // note the plus one, allows for an extra null
    char *args[MAXARGS+1];

    // print prompt.. fflush is needed because
    // stdout is line buffered, and won't
    // write to terminal until newline
    printf("%%> ");
    fflush(stdout);

    while(fgets(commandBuffer,CMD_BUFFSIZE,stdin) != NULL){
        //printf("%s",commandBuffer);

        // remove newline at end of buffer
        int cmdLen = strlen(commandBuffer);
        if (commandBuffer[cmdLen-1] == '\n'){
            commandBuffer[cmdLen-1] = '\0';
            cmdLen--;
                //printf("<%s>\n",commandBuffer);
        }

        int nargs = splitCommandLine(commandBuffer, args, MAXARGS);

        // add a null to end of array

        args[nargs] = NULL;

        // debugging
        printf("%d\n", nargs);
        int i;
        for (i = 0; i < nargs; i++){
           printf("%d: %s\n",i,args[i]);
        }
        // element just past nargs
        printf("%d: %p\n",i, args[i]);

        // TODO: check if 1 or more args (Step 2)
        int doInt;
        if (nargs > 0){
            doInt = doInternalCommand(args,nargs);
        }

        // TODO: if one or more args, call doInternalCommand  (Step 2)
        
        // TODO: if doInternalCommand returns 0, call doExternalCommand  (Step 3)
        int doExt;
        if (doInt == 0){
            doExt = doExternalCommand(args, nargs);
        }
        
        // TODO: if doExternalCommand returns 0, print error message (Step 2 & 3)
        // that the command was not found.
        if (doExt == 0){
            printf("Command was not found\n");
        }

        // print prompt
        printf("%%> ");
        fflush(stdout);
    }
    return 0;
}

////////////////////////////// String Handling (Step 1) ///////////////////////////////////

//+
// Function:	skipChar
//
// Purpose:	This function skips over a given char in a string
//		For security, will not skip null chars.
//
// Parameters:
//    charPtr	Pointer to string
//    skip	character to skip
//
// Returns:	Pointer to first character after skipped chars
//		ID function if the string doesn't start with skip,
//		or skip is the null character
//-

char * skipChar(char * charPtr, char skip){
    if (skip == '\0') return charPtr;
    while (*charPtr == skip){
	charPtr++;
    }
    return charPtr;
}

//+
// Funtion:	splitCommandLine
//
// Purpose:	TODO: give descritption of function
//
// Parameters:
//	TODO: parametrs and purpose
//
// Returns:	Number of arguments (< maxargs).
//
//-

// Purpose: The purpose of this function is to parse the shell input, 
// split each portion of the string by spaces and enter these split portions into the args list. 
// After parsing and filling the args array accordingly, the function will return the number of arguments that were found. 

int splitCommandLine(char * commandBuffer, char* args[], int maxargs){
    int numArgs = 0;
    char * curPos = commandBuffer;
    do {
	// skip leading blanks
	curPos = skipChar(curPos, ' ');
	// check for an argument
	if (*curPos != '\0'){
	    // *curpos not null means one more argument
	    if (numArgs == maxargs){
		fprintf(stderr,"exceeded max number of arguments(%d)\n",maxargs);
		return 0;
	    }
	    // save pointer to argument
	    args[numArgs++] = curPos;

	    // find next space, if it exists
	    // overwrite with null character to terminate argument string
	    char * nextSpace = strchr(curPos, ' ');
	    if (nextSpace == NULL){
		// no space in remainder of string, so this is
		// the last argument, move the curPos pointer
		// to the end of the string;
		curPos = strchr(curPos,'\0');
	    } else {
		// move curPos to next space
		curPos = nextSpace;
		// ovewrite with null and move to next char.
		*(curPos++) = '\0';
	    }
	}
    } while(*curPos != '\0');
    return numArgs;
}

////////////////////////////// External Program  (Note this is step 3, complete doInternalCommand first!!) ///////////////////////////////////

//+
// Funtion:	doProgram
//
// Purpose:	TODO: add description of funciton
//
// Parameters:
//	TODO: add paramters and description
//
// Returns	int
//		1 = found and executed the file
//		0 = could not find and execute the file

// Purpose: The purpose of this program is to determine if a path to an external program exists or not.
// If it doesn't exist then return zero, if it does than do the program.

int doProgram(char * args[], int nargs){

    int holdexecv = execv(args[0], args);

    if (holdexecv == -1){
        printf("Could not find external command");
        return 0;
    }

    else{

        return 1;
    }

}

// Purpose: The primary purpose of doExternalCommand is 
// to attempt to fork the current process to allows another file to be executed. 

int doExternalCommand(char * args[], int nargs){
  // find the executable
  // TODO: add body.
  // Note this is step 4, complete doInternalCommand first!!!

    int forkReturn = fork();
    
    // failure case
    if (forkReturn == -1){
        printf("Child process could not be created");
        return 0;
    }

    else if (forkReturn == 0){
        doProgram(args, nargs);
    }

    else {
        wait(NULL);
    }

  return 1;
}

////////////////////////////// Internal Command Handling (Step 2) ///////////////////////////////////

// define command handling function pointer type
typedef void(*commandFunc)(char * args[], int nargs);

// associate a command name with a command handling function
struct cmdStruct{
   char 	* cmdName;
   commandFunc 	cmdFunc;
};

// prototypes for command handling functions
// TODO: add prototype for each comamand function

void exitFunc();
void pwdFunc();
void lsFunc();


// list commands and functions
// must be terminated by {NULL, NULL} 
// in a real shell, this would be a hashtable.
struct cmdStruct commands[] = {
   // TODO: add entry for each command
   {"exit", exitFunc},
   {"pwd", pwdFunc},
   {"ls", lsFunc},
   { NULL, NULL}		// terminator
};

//+
// Function:	doInternalCommand
//
// Purpose:	TODO: add description
//
// Parameters:
//	TODO: add parameter names and descriptions
//
// Returns	int
//		1 = args[0] is an internal command
//		0 = args[0] is not an internal command
//-


// Purpose: he doInternalCommand function takes the arguments char *args [] and int nargs 
// and checks if the passed input is a valid internal command. 
// This is accomplished by comparing the first argument of the shell input to each element of a mapping struct called the cmdStruct.

int doInternalCommand(char * args[], int nargs){
    // TODO: function contents (step 3)

    int i = 0;
    while (commands[i].cmdName != NULL){
        if (strcmp(args[0], commands[i].cmdName) == 0){
            commands[i].cmdFunc(args, nargs);
            return 1;
        }

        i++;

    }
    
    return 0;
}

///////////////////////////////
// comand Handling Functions //
///////////////////////////////

// TODO: a function for each command handling function
// goes here. Also make sure a comment block prefaces
// each of the command handling functions.

void exitFunc(char * args[], int nargs){
    exit(0);
}

void pwdFunc(char *args[], int nargs){
    char* cwd = getcwd(NULL, 0);

    printf("%s\n", cwd);
    free(cwd);
}

void lsFunc(char *args[], int nargs){

    // base case
    struct dirent** namelist;
    int numEnts = 0;

    if (nargs == 2){
        if (strcmp(args[1],"-a") == 0){
            int numEnts = scandir(".", &namelist, NULL, NULL);
            for (int i = 0; i < numEnts; i++){
                printf("%s\n", namelist[i]->d_name);
            }
        } 

        else{
            fprintf(stderr, "Not a valid argument.");
            return;
        }
    }

    else if (nargs == 1){
        int numEnts = scandir(".", &namelist, filterArgs, NULL);
        for (int i = 0; i < numEnts; i++){
            printf("%s\n", namelist[i]->d_name);
        }
    }

    if (numEnts < 0){
        return;
    }

    for (int i = 0; i < numEnts; i++){
        free(namelist[i]);
    }
    free(namelist);
    
}

// d->d_name[0]

int filterArgs(const struct dirent* d){
   
    if (d->d_name[0] == '.'){
        return 0;
    }

    return 1; 

}
