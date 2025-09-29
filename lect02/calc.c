#include <stdio.h>
#include <stdlib.h>
#include <string.h> // 문자열 비교를 위해 추가

// 프로그램 사용법을 출력하는 함수
void print_usage(const char *program_name) {
    fprintf(stderr, "Usage: %s <num1> <operator> <num2>\n", program_name);
    fprintf(stderr, "Supported operators: +, -, *, /\n");
}

int main(int argc, char *argv[]) {
    // 1. 인수 개수 확인 (argc는 항상 4여야 함: 프로그램 이름, num1, operator, num2)
    if (argc != 4) {
        print_usage(argv[0]);
        return 1; // 오류 종료
    }
    
    // 2. 입력 값을 변수에 할당 및 변환
    // atof 대신 strtod를 사용하여 숫자 변환 오류를 더 안전하게 처리할 수도 있지만,
    // 여기서는 간결성을 위해 atof를 유지합니다.
    double a = atof(argv[1]);
    char op = argv[2][0];
    double b = atof(argv[3]);
    double result = 0.0; // 초기화
    
    // 연산자 문자열의 길이가 1인지 추가 확인 (예: "++" 같은 잘못된 입력 방지)
    if (strlen(argv[2]) != 1) {
        fprintf(stderr, "Error: Operator must be a single character.\n");
        print_usage(argv[0]);
        return 1;
    }

    // 3. 연산 수행 (switch-case는 이미 잘 사용하셨습니다)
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
            // 0으로 나누기 예외 처리 (매우 중요)
            if (b == 0.0) { // 실수 비교이므로 0.0을 사용
                fprintf(stderr, "Error: Division by zero is not allowed.\n");
                return 1; // 오류 종료
            }
            result = a / b;
            break;
        default:
            // 지원되지 않는 연산자 처리
            fprintf(stderr, "Error: Unknown operator '%c'.\n", op);
            print_usage(argv[0]);
            return 1; // 오류 종료
    }

    // 4. 결과 출력
    // %lf 대신 %g를 사용하여 불필요한 0을 제거하고 깔끔하게 출력할 수도 있습니다.
    printf("Result: %g\n", result);
    
    return 0; // 성공 종료
}