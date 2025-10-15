#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>
#include <math.h>

#define NUM_PROCESSES 4
#define TOTAL_TERMS 100


double calculate_taylor(int start, int end, double x) {
    double sum = 0.0;
    double term = 1.0;  // x^0 / 0! = 1
    
    // start까지의 term 값 미리 계산
    for (int i = 1; i < start; i++) {
        term = term * x / i;
    }
    
    // 실제 계산 구간
    for (int n = start; n < end; n++) {
        if (n > 0) {
            term = term * x / n;
        }
        sum += term;
    }
    
    return sum;
}

int main() {
    int pipes[NUM_PROCESSES][2];
    pid_t pid;
    double x = 1.0;
    int base_terms = TOTAL_TERMS / NUM_PROCESSES;
    int remainder = TOTAL_TERMS % NUM_PROCESSES;
    
    // 파이프 생성 및 fork
    for (int i = 0; i < NUM_PROCESSES; i++) {
        if (pipe(pipes[i]) == -1) {
            perror("pipe error");
            exit(EXIT_FAILURE);
        }
        
        pid = fork();
        
        if (pid < 0) {
            perror("fork error");
            exit(EXIT_FAILURE);
        }
        
        if (pid == 0) {
            // 자식 프로세스
            close(pipes[i][0]);
            
            int start = i * base_terms;
            int end = start + base_terms + (i == NUM_PROCESSES - 1 ? remainder : 0);
            
            double result = calculate_taylor(start, end, x);
            
            write(pipes[i][1], &result, sizeof(double));
            close(pipes[i][1]);
            
            exit(EXIT_SUCCESS);
        }
        
        // 부모는 쓰기 끝 닫기
        close(pipes[i][1]);
    }
    
    // 부모 프로세스 - 결과 수집
    double total = 0.0;
    for (int i = 0; i < NUM_PROCESSES; i++) {
        double partial_result;
        
        if (read(pipes[i][0], &partial_result, sizeof(double)) <= 0) {
            perror("read error");
            exit(EXIT_FAILURE);
        }
        
        total += partial_result;
        close(pipes[i][0]);
        wait(NULL);  // 각 자식 기다리면서 수집
    }
    
    printf("Multi-process Taylor series e^%.1f = %.10f\n", x, total);
    printf("math.h exp(%.1f) = %.10f\n", x, exp(x));
    printf("Difference: %.10e\n", fabs(total - exp(x)));
    
    return 0;
}