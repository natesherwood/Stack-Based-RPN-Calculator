#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "stack.h"


int main(int argc, char *argv[]) {
    if (argc < 2) {
        return 254;
    }

    FILE *fp = fopen(argv[1], "r");
    if (fp == NULL) {
        return 253;
    }

    char line[256];
    if (fgets(line, sizeof(line), fp) == NULL) {
        fclose(fp);
        return 251; 
    }
    fclose(fp);

    Stack s = newStack(100);
    char *token = strtok(line, " \n");

    while (token != NULL) {
        char *endptr;
        long long val = strtoll(token, &endptr, 10);

        if (*endptr == '\0') {
            push(&s, (int)val);
        }
        else if (token[1] == '\0') {
            int result = 0;
            int b, a;

            if (token[0] == '+' || token[0] == '-' ||
                token[0] == '*' || token[0] == '/') {

                if (isEmpty(s)) {
                    freeStack(s);
                    return 252;
                }
                b = pop(&s);

                if (isEmpty(s)) {
                    freeStack(s);
                    return 252;
                }
                a = pop(&s);

                if (token[0] == '+') result = a + b;
                else if (token[0] == '-') result = a - b;
                else if (token[0] == '*') result = a * b;
                else if (token[0] == '/') result = a / b;

                push(&s, result);
            }
        }

        token = strtok(NULL, " \n");
    }

    if (isEmpty(s)) {
        freeStack(s);
        return 252;
    }

    int final = pop(&s);
    if (!isEmpty(s)) {
        freeStack(s);
        return 251;
    }

    freeStack(s);
    return final;
}
