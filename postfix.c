#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <stdlib.h>
#define MAX 100

typedef struct {
    int data[MAX];
    int top;
} NumStack;  // 定义数字栈

void initNum(NumStack* s) {
    s->top = -1;
}

void pushNum(NumStack* s, int v) {
    if (s->top < MAX - 1)
        s->data[++s->top] = v;
}

int popNum(NumStack* s) {
    if (s->top >= 0)
        return s->data[s->top--];
    return 0;
}

int isNumEmpty(NumStack* s) {
    return s->top == -1;
}

typedef struct {
    char data[MAX];
    int top;
} OpStack;  // 定义运算符栈

void initop(OpStack* s) {
    s->top = -1;
}

void pushop(OpStack* s, char c) {
    if (s->top < MAX - 1)
        s->data[++s->top] = c;
}

char popop(OpStack* s) {
    if (s->top >= 0)
        return s->data[s->top--];
    return '\0';
}

char peekop(OpStack* s) {
    if (s->top >= 0)
        return s->data[s->top];
    return '\0';
}

int isEmptyop(OpStack* s) {
    return s->top == -1;
}

int priority(char op) {
    if (op == '+' || op == '-') return 1;
    if (op == '*' || op == '/') return 2;
    return 0;
}

int main() {
    char infix[100];

    printf("=== 最终版C语言计算器（支持整数 + - * / （）） ===\n");
    printf("输入算式，输入quit 退出\n");

    while (1) {
        printf("\n> ");
        fgets(infix, sizeof(infix), stdin);
        infix[strcspn(infix, "\n")] = '\0';

        if (strcmp(infix, "quit") == 0) break;

        // 每次循环都需要新的后缀表达式数组
        char postfix[200] = { 0 };
        OpStack opStack;
        initop(&opStack);
        int len = 0;  // postfix的长度

        for (int i = 0; infix[i] != '\0'; i++) {
            char c = infix[i];

            // 跳过空格
            if (c == ' ') continue;

            // 如果是数字
            if (isdigit(c)) {
                // 处理多位数字
                while (isdigit(infix[i])) {
                    postfix[len++] = infix[i++];
                }
                postfix[len++] = ' ';  // 数字后加空格分隔
                i--;  // 回退一步
                continue;
            }

            // 如果是左括号
            if (c == '(') {
                pushop(&opStack, c);
                continue;
            }

            // 如果是右括号
            if (c == ')') {
                while (!isEmptyop(&opStack) && peekop(&opStack) != '(') {
                    postfix[len++] = popop(&opStack);
                    postfix[len++] = ' ';
                }
                if (!isEmptyop(&opStack) && peekop(&opStack) == '(') {
                    popop(&opStack);  // 弹出左括号
                }
                continue;
            }

            // 如果是运算符 + - * /
            if (c == '+' || c == '-' || c == '*' || c == '/') {
                // 处理栈顶优先级高于或等于当前运算符的情况
                while (!isEmptyop(&opStack) && peekop(&opStack) != '(' &&
                    priority(peekop(&opStack)) >= priority(c)) {
                    postfix[len++] = popop(&opStack);
                    postfix[len++] = ' ';
                }
                pushop(&opStack, c);
                continue;
            }
        }

        // 弹出栈中剩余的所有运算符
        while (!isEmptyop(&opStack)) {
            postfix[len++] = popop(&opStack);
            postfix[len++] = ' ';
        }

        // 确保字符串正确结束（如果最后一个字符是空格，可以保留）
        postfix[len] = '\0';

        // 显示转换结果
        printf("中缀：%s\n", infix);
        printf("后缀：%s\n", postfix);

        // 计算后缀表达式
        NumStack numStack;
        initNum(&numStack);

        // 使用strtok分割字符串
        char* token = strtok(postfix, " ");
        while (token != NULL) {
            if (isdigit(token[0])) {
                pushNum(&numStack, atoi(token));
            }
            else {
                // 需要两个操作数
                if (!isNumEmpty(&numStack)) {
                    int b = popNum(&numStack);
                    int a = popNum(&numStack);  // 注意：先弹出的是第二个操作数

                    switch (token[0]) {
                    case '+':
                        pushNum(&numStack, a + b);
                        break;
                    case '-':
                        pushNum(&numStack, a - b);
                        break;
                    case '*':
                        pushNum(&numStack, a * b);
                        break;
                    case '/':
                        if (b != 0) {
                            pushNum(&numStack, a / b);
                        }
                        else {
                            printf("错误：除数不能为零！\n");
                            goto next_input;
                        }
                        break;
                    }
                }
            }
            token = strtok(NULL, " ");
        }

        if (!isNumEmpty(&numStack)) {
            int result = popNum(&numStack);
            printf("结果：%d\n", result);
        }
        else {
            printf("错误：无法计算结果\n");
        }

    next_input:
        continue;
    }

    printf("再见!\n");
    return 0;
}