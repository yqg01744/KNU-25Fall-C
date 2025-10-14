#include <stdio.h>
#include <stdlib.h>
#include <string.h> 

void print_usage(const char *program_name) {
    fprintf(stderr, "Usage: %s <num1> <operator> <num2>\n", program_name);
    fprintf(stderr, "Supported operators: +, -, *, /\n");
}

int main(int argc, char *argv[]) {
    if (argc != 4) {
        print_usage(argv[0]);
        return 1; 
    }
    
    double a = atof(argv[1]);  // 이 라인이 빠져있었습니다!
    char op = argv[2][0];
    double b = atof(argv[3]);
    double result = 0.0; 
    
    if (strlen(argv[2]) != 1) {
        fprintf(stderr, "Error: Operator must be a single character.\n");
        print_usage(argv[0]);
        return 1;
    }
    
    switch(op) {
        case '+':
            result = a + b;
            break;
        case '-':
            result = a - b;
            break;
        case '*':
            result = a * b;
            break;
        case '/':
            if (b == 0.0) {
                fprintf(stderr, "Error: Division by zero is not allowed.\n");
                return 1; 
            }
            result = a / b;
            break;
        default:
            fprintf(stderr, "Error: Unknown operator '%c'.\n", op);
            print_usage(argv[0]);
            return 1; 
    }
    
    printf("Result: %g\n", result);
    
    return 0; 
}
