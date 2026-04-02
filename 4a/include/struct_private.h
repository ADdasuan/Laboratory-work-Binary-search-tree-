#ifndef STRUCT_PRIVATE
#define STRUCT_PRIVATE
#include <stdio.h>

typedef struct Node {
    unsigned int key;
    unsigned int* info;
    struct Node *left,
                *right;
} Node;

typedef struct BiTree {
    Node* root;
} BiTree;

BiTree* create_BiTree();

void free_node(Node* current_node);

void free_BiTree(BiTree* tree);

Node* internal_search(const BiTree* tree, unsigned int key, int seq_number, Node** parent_ptr);

void print_tree_recursive(const Node* node, int level, int is_right);

void dot_export_recursive(FILE* f, Node* node);

#endif
