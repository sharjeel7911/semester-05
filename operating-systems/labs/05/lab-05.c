/*
  Write a C program in which the parent process receives an integer array through
  command-line arguments and passes it to each of its two child processes using pipe.
  Child1 process will find the sum of array elements, child2 will find min of array
  elements and return their respective results back to parent process using separate pipes.
  The parent processes will print min and sum value on the terminal.
  HINT: You need to create 4 separate pipes for this task.
*/

#include <stdio.h>
#include <stdlib.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <unistd.h>

#define r 0
#define w 1

int find_sum(const int* arr, int n) {
	int sum = 0;
	for (int i = 0; i < n; i++) {
		sum += arr[i];
	}
	return sum;
}

int find_min(const int* arr, int n) {
	int min_val = arr[0];
	for (int i = 1; i < n; i++) {
		if (arr[i] < min_val) {
			min_val = arr[i];
		}
	}
	return min_val;
}

int main(int argc, char** argv) {
	if (argc < 2) {
		printf("Usage: %s <num1> <num2> ... <numN>\n", argv[0]);
		return 1;
	}

	int n = argc - 1;
	int* arr = malloc(n * sizeof(int));
	if (!arr) {
		perror("Memory allocation failed");
		return 1;
	}

	for (int i = 0; i < n; i++) {
		arr[i] = atoi(argv[i + 1]);
	}

	int fd1[2], fd2[2];
	int fd3[2], fd4[2];

	if (pipe(fd1) == -1 || pipe(fd2) == -1 || pipe(fd3) == -1 || pipe(fd4) == -1) {
		perror("Pipe creation failed");
		free(arr);
		return 1;
	}

	// ==================== Fork Child 1 ====================
	pid_t pid_1 = fork();
	if (pid_1 < 0) {
		perror("Fork 1 failed");
		free(arr);
		return 1;
	}

	// ==================== Fork Child 2 ====================
	pid_t pid_2 = -1;
	if (pid_1 > 0) {
		pid_2 = fork();
		if (pid_2 < 0) {
			perror("Fork 2 failed");
			free(arr);
			return 1;
		}
	}

	// ==================== PARENT PROCESS ====================
	if (pid_1 > 0 && pid_2 > 0) {
		// Close read ends for parent-to-child pipes
		close(fd1[r]);
		close(fd3[r]);

		// Close write ends for child-to-parent pipes
		close(fd2[w]);
		close(fd4[w]);

		// Send full array to both child processes
		write(fd1[w], arr, n * sizeof(int));
		close(fd1[w]);

		write(fd3[w], arr, n * sizeof(int));
		close(fd3[w]);

		// Read sum from Child 1 and min from Child 2
		int sum = 0, min_val = 0;
		read(fd2[r], &sum, sizeof(int));
		close(fd2[r]);

		read(fd4[r], &min_val, sizeof(int));
		close(fd4[r]);

		// Reap children
		wait(NULL);
		wait(NULL);

		// Output results
		printf("Sum of array elements (from Child 1): %d\n", sum);
		printf("Minimum array element (from Child 2): %d\n", min_val);

		free(arr);
		return 0;
	}

	// ==================== CHILD 01 (Calculates Sum) ====================
	if (pid_1 == 0) {
		// Close Child 2 pipes completely
		close(fd3[r]);
		close(fd3[w]);
		close(fd4[r]);
		close(fd4[w]);

		// Close unused ends for Child 1
		close(fd1[w]);
		close(fd2[r]);

		// Receive array from parent
		read(fd1[r], arr, n * sizeof(int));
		close(fd1[r]);

		// Calculate sum
		int sum = find_sum(arr, n);

		// Send sum back to parent
		write(fd2[w], &sum, sizeof(int));
		close(fd2[w]);

		free(arr);
		exit(0);
	}

	// ==================== CHILD 02 (Calculates Min) ====================
	if (pid_2 == 0) {
		// Close Child 1 pipes completely
		close(fd1[r]);
		close(fd1[w]);
		close(fd2[r]);
		close(fd2[w]);

		// Close unused ends for Child 2
		close(fd3[w]);
		close(fd4[r]);

		// Receive array from parent
		read(fd3[r], arr, n * sizeof(int));
		close(fd3[r]);

		// Calculate minimum
		int min_val = find_min(arr, n);

		// Send min back to parent
		write(fd4[w], &min_val, sizeof(int));
		close(fd4[w]);

		free(arr);
		exit(0);
	}
	return 0;
}