#include "stack.h"
#include <stdlib.h>

Stack* create_stack() {
    Stack* stack_new = (Stack*)malloc(sizeof(Stack));
    if (stack_new == NULL) {
        return NULL;
    }
    stack_new->top = NULL;
    return stack_new;
}

void free_stack(Stack* stack) {
    if (stack == NULL) {
        return;
    }
    StackNode* node_current = stack->top;
    while (node_current) {
        StackNode* node_temp = node_current;
        node_current = node_current->next;
        free(node_temp);
    }
    free(stack);
}

int stack_push(Stack* stack, Node* value) {
    if (stack == NULL) {
        return 0;
    }
    StackNode* new_node = (StackNode*)malloc(sizeof(StackNode));
    if (new_node == NULL) {
        return 0;
    }
    new_node->tree_node = value;
    new_node->next = stack->top;
    stack->top = new_node;
    return 1;
}

Node* stack_pop(Stack* stack) {
    if (stack == NULL || stack->top == NULL) {
        return NULL;
    }
    StackNode* top_node = stack->top;
    Node* value = top_node->tree_node;
    stack->top = top_node->next;
    free(top_node);
    return value;
}

int stack_is_empty(const Stack* stack) {
    return stack == NULL || stack->top == NULL;
}
