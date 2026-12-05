#include "stack.h"
#include <stdio.h>
#include <stdlib.h>

void stack_init(Stack *s) {
    s->top = NULL;
    s->size = 0;
}

bool stack_push(Stack *s, int value) {
    Node *new_node = (Node *)malloc(sizeof(Node));
    if (new_node == NULL) {
        return false;
    }

    new_node->data = value;
    new_node->next = s->top;
    s->top = new_node;
    s->size++;

    return true;
}

bool stack_pop(Stack *s, int *out_value) {
    if (stack_is_empty(s)) {
        return false;
    }

    Node *temp = s->top;
    *out_value = temp->data;
    s->top = temp->next;
    s->size--;

    free(temp);
    return true;
}

bool stack_is_empty(const Stack *s) {
    return s->top == NULL;
}

int stack_peek(const Stack *s) {
    if (stack_is_empty(s)) {
        return -1;
    }
    return s->top->data;
}

void stack_print(const Stack *s) {
    if (stack_is_empty(s)) {
        printf("Стек пуст.\n");
        return;
    }

    Node *current = s->top;
    printf("Стек (сверху вниз): ");
    while (current != NULL) {
        printf("%d ", current->data);
        current = current->next;
    }

    printf("\n");
}

void stack_free(Stack *s) {
    int temp;
    while (stack_pop(s, &temp)) {}
}
