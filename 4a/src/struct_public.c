#include <stdlib.h>
#include "struct_public.h"
#include "struct_private.h"
#include <limits.h>
#include <string.h>
#include <unistd.h>
#include "input_check.h"
#include "stack.h"

Err_Func add_el(BiTree* tree, unsigned int key, unsigned int* info){
	if (tree == NULL) {
        return FUNC_UNLUCK;
	}

	Node* node_new = (Node*)malloc(sizeof(Node));
	node_new->key = key;
	node_new->info = (unsigned int*)malloc(sizeof(unsigned int));
	*(node_new->info) = *info;
	node_new->left = node_new->right = NULL;

    if (tree->root == NULL) {
        tree->root = node_new;
        return FUNC_SUCCESS;
    }

	Node* node_current = tree->root;
    int flag = 0;
    while (flag == 0) {
        if (key < node_current->key) {
            if (!node_current->left) {
                node_current->left = node_new;
                flag = 1;
                return FUNC_SUCCESS;
            }
            node_current = node_current->left;
        } else {
            if (!node_current->right) {
                node_current->right = node_new;
                flag = 1;
                return FUNC_SUCCESS;
            }
            node_current = node_current->right;
        }
    }
    return FUNC_UNLUCK;
}

Err_Func del_el(BiTree* tree, unsigned int key) {
    if (tree == NULL) {
        return FUNC_UNLUCK;
    }
    Node* node_parent = NULL;
    Node* node_target = internal_search(tree, key, 0, &node_parent);
    
    if (node_target == NULL) return FUNC_UNLUCK;
    
    if (!node_target->left) {
        Node* new_child = node_target->right;
        
        if (node_parent == NULL) {
            tree->root = new_child;
        } else if (node_parent->left == node_target) {
            node_parent->left = new_child;
        } else {
            node_parent->right = new_child;
        }
        
        free(node_target->info);
        free(node_target);
    }
    else if (node_target->right == NULL) {
        Node* new_child = node_target->left;
        
        if (node_parent == NULL) {
            tree->root = new_child;
        } else if (node_parent->left == node_target) {
            node_parent->left = new_child;
        } else {
            node_parent->right = new_child;
        }
        
        free(node_target->info);
        free(node_target);
    }
    else {
        Node* node_successor = node_target->left;
        Node* node_succ_parent = node_target;
        
        while (node_successor->right) {
            node_succ_parent = node_successor;
            node_successor = node_successor->right;
        }
        
        free(node_target->info);
        node_target->key = node_successor->key;
        node_target->info = node_successor->info;
        
        if (node_succ_parent == node_target) {
            node_succ_parent->left = node_successor->left;
        } else {
            node_succ_parent->right = node_successor->left;
        }
        
        free(node_successor);
    }
    
    return FUNC_SUCCESS;
}

Node* search_to_key(const BiTree* tree, unsigned int key, int seq_number) {
    if (tree == NULL) {
        return NULL;
    }
    return internal_search((BiTree*)tree, key, seq_number, NULL);
}

Err_Func traversing_BiTree(const BiTree* tree, unsigned int limit, int use_limit, int silent_mode) {
    if (tree == NULL || tree->root == NULL) return FUNC_UNLUCK;

    Stack* stack = create_stack();
    if (stack == NULL) {
        return FUNC_MEMORY_ERROR;
    }

    int found = 0;
    Node* node_current = tree->root;

    while (!stack_is_empty(stack) || node_current) {
        while (node_current) {
            if (!stack_push(stack, node_current)) {
                free_stack(stack);
                return FUNC_MEMORY_ERROR;
            }
            node_current = node_current->left;
        }

        node_current = stack_pop(stack);

        if (!use_limit || node_current->key <= limit) {
            if (!silent_mode) {
                if (use_limit && limit == 0) {
                    if (node_current->key == 0) {
                        printf("Key: %u, Info: %u\n", node_current->key, *(node_current->info));
                        found = 1;
                    }
                } else {
                    printf("Key: %u, Info: %u\n", node_current->key, *(node_current->info));
                    found = 1;
                }
            } else {
                found = 1;
            }
        }

        if (!use_limit) {
            node_current = node_current->right;
        } else {
            if (limit == 0) {
                node_current = (node_current->key == 0) ? node_current->right : NULL;
            } else {
                node_current = (node_current->key <= limit) ? node_current->right : NULL;
            }
        }
    }

    free_stack(stack);
    return found ? FUNC_SUCCESS : FUNC_UNLUCK;
}

Node* special_search(const BiTree* tree, int seq_number) {
    if (tree == NULL || tree->root == NULL) return NULL;
    
    Node* node_current = tree->root;
    while (node_current->left) {
        node_current = node_current->left;
    }
    unsigned min_key = node_current->key;
    return internal_search((BiTree*)tree, min_key, seq_number, NULL);
}

Err_Func output_tree(const BiTree* tree) {
    if (tree == NULL || tree->root == NULL) {
        printf("\n");
        return FUNC_UNLUCK;
    }

    printf("\n──── Tree ────\n");
    print_tree_recursive(tree->root, 0, 0);
    printf("─────────────────────────\n");
    return FUNC_SUCCESS;
}

Err_Func graphical_output(const BiTree* tree) {
    if (tree == NULL) return FUNC_UNLUCK;
    
    if (tree->root == NULL) {
        printf("Tree is empty. Nothing to visualize.\n");
        return FUNC_UNLUCK;
    }
    
    FILE* file = fopen("tree.dot", "w");
    if (file == NULL) {
        return FUNC_UNLUCK;
    }
    fprintf(file, "digraph G {\n");
    fprintf(file, "  node [shape=circle, fontname=\"Arial\", fontsize=12];\n");
    fprintf(file, "  edge [arrowhead=vee];\n\n");
    
    dot_export_recursive(file, tree->root);
    
    fprintf(file, "}\n");
    fclose(file);
    
    if (system("command -v dot >/dev/null 2>&1") != 0) {
        return FUNC_UNLUCK;
    }
    
    int result = system("dot -Tpng tree.dot -o tree.png 2>/dev/null");
    if (result != 0) {
        return FUNC_UNLUCK;
    }
    
    if (access("tree.png", F_OK) != 0) {
        return FUNC_UNLUCK;
    }
    
    if (system("xdg-open tree.png >/dev/null 2>&1") != 0) {
        system("open tree.png >/dev/null 2>&1");
    }
    
    return FUNC_SUCCESS;
}

Err_Func import_to_txt(BiTree* tree, const char* file_name) {
    if (tree == NULL) return FUNC_UNLUCK;
    FILE* import_file = fopen(file_name, "r");
    if (import_file == NULL) return FUNC_UNLUCK;

    char* stroka = NULL;
    unsigned key = 0, info = 0;
    unsigned* info_ptr = NULL;
    int stroka_count = 0;
    Err_Func status = FUNC_UNLUCK;

    while ((stroka = file_readline(import_file)) != NULL) {
        if (stroka_count % 2 == 0) {
            if (sscanf(stroka, "%u", &key) != 1) {
                goto go_free;
            }
        } else {
            if (sscanf(stroka, "%u", &info) != 1) {
                goto go_free;
            }

            info_ptr = malloc(sizeof(unsigned));
            if (!info_ptr) {
                goto go_free;
            }
            *info_ptr = info;

            if (add_el(tree, key, info_ptr) != FUNC_SUCCESS) {
                if (info_ptr) {
                    free(info_ptr);
                }
                goto go_free;
            }
            if (info_ptr) {
                free(info_ptr);
                info_ptr = NULL;
            }
        }
        free(stroka);
        stroka = NULL; 
        stroka_count++;
    }

    status = (stroka_count > 0 && stroka_count % 2 == 0) ? FUNC_SUCCESS : FUNC_UNLUCK;

go_free:
    if (stroka) {
        free(stroka);
        stroka = NULL;
    }
    fclose(import_file);
    return status;
}
