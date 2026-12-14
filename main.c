#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <errno.h>
#include <limits.h>

#define MAX_STACK 100
#define MAX_EXPR  512

typedef struct {
    int items[MAX_STACK];
    int top;
} Stack;

void initialize(Stack *s) {
    s->top = -1;
}

int push(Stack *s, int value) {
    if (s->top == MAX_STACK - 1) {
        return 0; /* Stack overflow */
    }
    s->items[++s->top] = value;
    printf("PUSH %d\n", value);
    return 1;
}

int pop(Stack *s, int *value) {
    if (s->top == -1) {
        return 0; /* Stack underflow */
    }
    *value = s->items[s->top--];
    printf("POP  %d\n", *value);
    return 1;
}

void displayStack(const Stack *s) {
    int i;
    printf("Stack (bottom -> top): ");
    if (s->top == -1) {
        printf("[empty]");
    } else {
        for (i = 0; i <= s->top; i++) {
            printf("%d ", s->items[i]);
        }
    }
    printf("\n");
}

/* Returns 1 when token is a valid integer; otherwise returns 0. */
int parseInteger(const char *token, int *value) {
    char *end;
    long parsed;

    errno = 0;
    parsed = strtol(token, &end, 10);

    if (token[0] == '\0' || *end != '\0' ||
        errno == ERANGE || parsed < INT_MIN || parsed > INT_MAX) {
        return 0;
    }

    *value = (int)parsed;
    return 1;
}

/* Evaluates a space-separated postfix expression.
   Returns 1 on success and stores the result in result.
   Returns 0 if the expression is malformed or an error occurs. */
int evaluatePostfix(const char *expression, int *result) {
    Stack stack;
    char copy[MAX_EXPR];
    char *token;
    int a, b, value;

    if (expression == NULL || result == NULL ||
        strlen(expression) >= sizeof(copy)) {
        printf("Error: Invalid or too-long expression.\n");
        return 0;
    }

    strcpy(copy, expression);
    initialize(&stack);

    token = strtok(copy, " \t\r\n");
    if (token == NULL) {
        printf("Error: Expression is empty.\n");
        return 0;
    }

    while (token != NULL) {
        if (parseInteger(token, &value)) {
            if (!push(&stack, value)) {
                printf("Error: Stack overflow.\n");
                return 0;
            }
            displayStack(&stack);
        } else if (strlen(token) == 1 &&
                   strchr("+-*/", token[0]) != NULL) {
            if (stack.top < 1) {
                printf("Error: Missing operand for operator '%s'.\n", token);
                return 0;
            }

            /* In postfix evaluation, the first popped value is the
               right operand and the second popped value is the left. */
            if (!pop(&stack, &b) || !pop(&stack, &a)) {
                printf("Error: Stack underflow.\n");
                return 0;
            }

            switch (token[0]) {
                case '+':
                    value = a + b;
                    break;
                case '-':
                    value = a - b;
                    break;
                case '*':
                    value = a * b;
                    break;
                case '/':
                    if (b == 0) {
                        printf("Error: Division by zero.\n");
                        return 0;
                    }
                    value = a / b; /* Integer division */
                    break;
                default:
                    printf("Error: Invalid operator.\n");
                    return 0;
            }

            printf("Apply %d %c %d = %d\n", a, token[0], b, value);

            if (!push(&stack, value)) {
                printf("Error: Stack overflow.\n");
                return 0;
            }
            displayStack(&stack);
        } else {
            printf("Error: Invalid token '%s'. Use integers and + - * /.\n",
                   token);
            return 0;
        }

        token = strtok(NULL, " \t\r\n");
    }

    if (stack.top != 0) {
        printf("Error: Malformed expression; %d values remain on the stack.\n",
               stack.top + 1);
        return 0;
    }

    *result = stack.items[stack.top];
    return 1;
}

int main(void) {
    char expression[MAX_EXPR];
    int answer;

    printf("Enter a space-separated postfix expression:\n");
    if (fgets(expression, sizeof(expression), stdin) == NULL) {
        printf("Error: Could not read expression.\n");
        return 1;
    }

    printf("\n--- Stack operations ---\n");
    if (evaluatePostfix(expression, &answer)) {
        printf("\nFinal result = %d\n", answer);
        return 0;
    }

    printf("\nPostfix evaluation failed.\n");
    return 1;
}
