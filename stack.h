#ifndef STACK_H
#define STACK_H

#include <stdbool.h>
#include <stddef.h>

typedef struct Node {
    int data;
    struct Node *next;
} Node;

typedef struct {
    Node *top;
    size_t size;
} Stack;

void stack_init(Stack *s);
bool stack_push(Stack *s, int value);
bool stack_pop(Stack *s, int *out_value);
bool stack_is_empty(const Stack *s);
int stack_peek(const Stack *s);
void stack_print(const Stack *s);
void stack_free(Stack *s);

#endif
