#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <fcntl.h>

#define r 0
#define w 1

int main(){
    int boys[3][3], girls[3][3], faculty[3][3];


    printf("For boys\n");
    for(int i = 0; i < 3; i++){
        printf("Room %d (Fan, AC, Light): ", i + 1 );
        for(int j = 0; j < 3; j++){
            scanf("%d", &boys[i][j]);
        }
    }

    printf("For girls\n");
    for(int i = 0; i < 3; i++){
        printf("Room %d (Fan, AC, Light): ", i + 1 );
        for(int j = 0; j < 3; j++){
            scanf("%d", &girls[i][j]);
        }
    }

    printf("For faculty\n");
    for(int i = 0; i < 3; i++){
        printf("Room %d (Fan, AC, Light): ", i + 1 );
        for(int j = 0; j < 3; j++){
            scanf("%d", &faculty[i][j]);
        }
    }

    int fd1[2], fd2[2], fd3[2], fd4[2], fd5[2], fd6[2];
    if(pipe(fd1) == -1 || pipe(fd2) == -1 || pipe(fd3) == -1 || pipe(fd4) == -1 || pipe(fd5) == -1 || pipe(fd6) == -1){
        perror("pipe err");
        return 1;
    }

    pid_t pid1 = fork();
    if(pid1 < 0){
        perror("fork err");
        return 1;
    }

    pid_t pid2 = -1;
    if(pid1 > 0){
        pid2 = fork();
    }

    pid_t pid3 = -1;
    if(pid1 > 0){
        pid3 = fork();
    }

    if(pid1 > 0 && pid2 > 0 && pid3 > 0){
        // close(fd1[w]);
        close(fd1[r]);
        
        // close(fd2[r]);
        close(fd2[w]);

        close(fd3[r]);
        // close(fd3[w]);

        // close(fd4[r]);
        close(fd4[w]);

        close(fd5[r]);
        // close(fd5[w]);

        // close(fd6[r]);
        close(fd6[w]);


        write(fd1[w], boys, sizeof(boys));
        close(fd1[w]);

        write(fd3[w], girls, sizeof(girls));
        close(fd3[w]);

        write(fd5[w], faculty, sizeof(faculty));
        close(fd5[w]);

        int count1 = -1, count2 = -2, count3 = -1;

        read(fd2[r], &count1, sizeof(int));
        close(fd2[r]);

        read(fd4[r], &count2, sizeof(int));
        close(fd4[r]);

        read(fd6[r], &count3, sizeof(int));
        close(fd6[r]);

        wait(NULL);
        wait(NULL);
        wait(NULL);

        // ===============================

        printf("Final Hostel Report\n");

        printf("Boys Hostel\n");
        printf("High: %d\n", count1);
        printf("Normal: %d", 3 - count1);

        printf("\n\n");

        printf("Girls Hostel\n");
        printf("High: %d\n", count2);
        printf("Normal: %d", 3 - count2);

        printf("\n\n");

        printf("Facultycl Hostel\n");
        printf("High: %d\n", count3);
        printf("Normal: %d", 3 - count3);

        printf("\n\n");

        return 0;
    }

    else if(pid1 == 0){
        close(fd1[w]);
        // close(fd1[r]);
        
        close(fd2[r]);
        // close(fd2[w]);

        close(fd3[r]);
        close(fd3[w]);

        close(fd4[r]);
        close(fd4[w]);

        close(fd5[r]);
        close(fd5[w]);

        close(fd6[r]);
        close(fd6[w]);

        int arr[3][3];

        read(fd1[r], arr, sizeof(arr));
        close(fd1[r]);


        int count = 0;
        for(int i = 0; i < 3; i++){
            int sum = 0;
            for(int j = 0; j < 3; j++){
                sum += arr[i][j];
                if(sum > 100){
                    count++;
                    break;
                }
            }
        }

        write(fd2[w], &count, sizeof(int));
        close(fd2[w]);
    }

    else if(pid2 == 0){
        close(fd1[w]);
        close(fd1[r]);
        
        close(fd2[r]);
        close(fd2[w]);

        // close(fd3[r]);
        close(fd3[w]);

        close(fd4[r]);
        // close(fd4[w]);

        close(fd5[r]);
        close(fd5[w]);

        close(fd6[r]);
        close(fd6[w]);

        int arr[3][3];

        read(fd3[r], arr, sizeof(arr));
        close(fd3[r]);


        int count = 0;
        for(int i = 0; i < 3; i++){
            int sum = 0;
            for(int j = 0; j < 3; j++){
                sum += arr[i][j];
                if(sum > 100){
                    count++;
                    break;
                }
            }
        }

        write(fd4[w], &count, sizeof(int));
        close(fd4[w]);
    }

    else if(pid3 == 0){
        close(fd1[w]);
        close(fd1[r]);
        
        close(fd2[r]);
        close(fd2[w]);

        close(fd3[r]);
        close(fd3[w]);

        close(fd4[r]);
        close(fd4[w]);

        // close(fd5[r]);
        close(fd5[w]);

        close(fd6[r]);
        // close(fd6[w]);

        int arr[3][3];

        read(fd5[r], arr, sizeof(arr));
        close(fd5[r]);


        int count = 0;
        for(int i = 0; i < 3; i++){
            int sum = 0;
            for(int j = 0; j < 3; j++){
                sum += arr[i][j];
                if(sum > 100){
                    count++;
                    break;
                }
            }
        }

        write(fd6[w], &count, sizeof(int));
        close(fd6[w]);
    }

    return 0;
}