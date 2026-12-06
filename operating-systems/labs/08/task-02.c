#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <fcntl.h>

/*
grep "Linux" < data.txt > result.txt
*/

int main(){
    pid_t pid = fork();
    if(pid < 0){
        perror("fork error");
        return 1;
    }

    if(pid == 0){
        int in = open("data.txt", O_RDONLY);
        int out = open("result.txt", O_WRONLY | O_CREAT | O_TRUNC, 0644);

        dup2(in, 0);
        close(in);

        dup2(out, 1);
        close(out);

        execlp("grep", "grep", "Linux", NULL);
        perror("execlp error");
        return 1;
    }

    wait(NULL);

    return 0;
}