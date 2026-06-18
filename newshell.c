#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <sys/wait.h>
#include <stdlib.h>

int main (){
	char input [4096];
	char *args [128];
	while(1){
		printf("shell>");
		fflush(stdout);
		
		if(fgets(input,4096,stdin) == NULL)
		{
			printf("fgets error ");
			continue;
		}
		input[strcspn(input, "\n")] = '\0';
		if ( strcmp(input , "exit")==0){
			printf("command aborted\n ");
			break;
		}
		int i = 0;
char *token = strtok(input, " ");

while(token != NULL)
{
    args[i] = token;
    i++;
    token = strtok(NULL, " ");
}

args[i] = NULL;

 	if (args[0]==NULL){
 		continue;
 	}
 	 if ( strcmp( args[0] , "cd")==0){
 	if(args[1] ==NULL){
 		printf("error : missing directory\n ");
 	}
 	else {
 		if(chdir(args[1]) != 0){
 			perror("cd");
 		}
 	}
 	continue;
 	 }

	pid_t pid = fork();
	if(pid == 0){
		execvp(args[0],args);
		perror("execvp");
		exit(1);
	}
	else if (pid > 0){
		wait(NULL);
	}
	else{
		perror("fork");
	}
	}
}

		