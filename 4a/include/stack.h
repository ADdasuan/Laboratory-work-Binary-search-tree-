#ifndef STACK_H
#define STACK_H

#include "struct_private.h"

typedef struct StackNode {
    Node* tree_node;          
    struct StackNode* next; 
} StackNode;

typedef struct Stack {
    StackNode* top;
} Stack;

Stack* create_stack();
void free_stack(Stack* stack);
int stack_push(Stack* stack, Node* value);
Node* stack_pop(Stack* stack);
int stack_is_empty(const Stack* stack);

#endif
