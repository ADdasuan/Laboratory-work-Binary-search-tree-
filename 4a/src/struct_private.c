#include "struct_private.h"
#include <stdlib.h>

BiTree* create_BiTree(){
    BiTree* new_tree = (BiTree*)malloc(sizeof(BiTree));
    if (new_tree == NULL) {
        return NULL;
    }
    new_tree->root = NULL;
    return new_tree;
}

void free_node(Node* node_current){
    if (node_current == NULL) {
        return;
    }

    if (node_current->info) {
        free(node_current->info);
    }
    free(node_current);
}

void free_BiTree(BiTree* tree){
    if (tree == NULL) {
        return;
    }
    Node* node_current = tree->root;
    while (node_current != NULL) {
        if (node_current->left != NULL) {
            Node* predecessor_current = node_current->left;
            while (predecessor_current->right != NULL) {
                predecessor_current = predecessor_current->right;
            }
            predecessor_current->right = node_current->right;
            Node* node_next = node_current->left;
            free_node(node_current);
            node_current = node_next;
        }
        else {
            Node* node_next = node_current->right;
            free_node(node_current);
            node_current = node_next;
        }
    }
    if(tree!=NULL){
    	free(tree);
    	tree=NULL;
    }
}

Node* internal_search(const BiTree* tree, unsigned int key, int seq_number, Node** parent_ptr) {
    if (!tree || !tree->root) return NULL;

    Node* current = tree->root;
    Node* parent = NULL;
    int count = 0;

    while (current) {
        if (key < current->key) {
            parent = current;
            current = current->left;
        } else if (key > current->key) {
            parent = current;
            current = current->right;
        } else {
            if (count == seq_number) {
                if (parent_ptr) *parent_ptr = parent;
                return current;
            }
            count++;
            parent = current;
            current = current->right;
        }
    }

    return NULL;
}

void print_tree_recursive(const Node* node, int level, int is_right) {
    if (!node) return;

    print_tree_recursive(node->right, level + 1, 1);

    for (int i = 0; i < level; ++i) {
        printf("    ");
    }

    if (level > 0) {
        printf(is_right ? "┌── " : "└── ");
    }

    printf("%u\n", node->key);

    print_tree_recursive(node->left, level + 1, 0);
}

void dot_export_recursive(FILE* f, Node* node) {
    if (!node) return;

    fprintf(f, "  \"%p\" [label=\"%u\\ninfo: %u\"];\n",
            (void*)node, node->key, *(node->info));

    if (node->left) {
        fprintf(f, "  \"%p\" -> \"%p\" [label=\"L\"];\n",(void*)node, (void*)node->left);
        dot_export_recursive(f, node->left);
    }

    if (node->right) {
        fprintf(f, "  \"%p\" -> \"%p\" [label=\"R\"];\n",(void*)node, (void*)node->right);
        dot_export_recursive(f, node->right);
    }
}
