#include <stdio.h>
#define MAX 100
typedef struct {
	int data[MAX];
	int top;
}Stack;

void init(Stack *s) {
	s->top = -1;
}

void push(Stack *s, int value) {
	s->top++;

	s->data[s->top] = value;
}

int pop(Stack* s) {
	int value = s->data[s->top];
	s->top--;

	return value;
}

int peek(Stack* s) {
	return s->data[s->top];
}

int isEmpty(Stack* s) {
	return s->top == -1;
}

int main() {
	Stack s;
	init(&s);

	push(&s, 10);
	push(&s, 20);
	push(&s, 30);

	printf("top = %d\n", peek(&s));
	printf("get out :%d\n", pop(&s));
	printf("get out :%d\n", pop(&s));
	printf("now top = %d\n", peek(&s));
	printf("top = %d\n",peek(&s));

	return 0;
}