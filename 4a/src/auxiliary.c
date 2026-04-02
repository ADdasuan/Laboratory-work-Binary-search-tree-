#include <stdio.h>
#include "timing.h"
#include <stdlib.h>
#include "struct_public.h"
#include "macros_for_return.h"
#include "input_check.h"
#include <limits.h>
#include <readline/readline.h>
#include <ctype.h>             
#include <string.h>
#include <stdbool.h>

void menu(){
    printf("\n________Work this Bi Tree________\n");
	printf("1) Add element in tree \n");
    printf("2) Delete element in tree \n");
    printf("3) Bypass tree \n");
    printf("4) Search by key in the tree \n");
    printf("5) Special search int the tree\n");
    printf("6) Formatted tree output in the form of a tree \n");
    printf("7) Graphical output of the tree \n");
    printf("8) Loading a tree from a text file \n");
    printf("9) Timing functions \n");
    printf("\n_________________________________\n");

}

Err_Dialog block_add(BiTree *tree) {
    if(tree == NULL) {
        return DIALOG_UNLUCK;
    }

    unsigned int key;
    unsigned *info = (unsigned*)malloc(sizeof(unsigned int));

    if (input_unsigned(&key,"Enter key: \n") == INPUT_CTRL_D) {
        if (info) {
            free(info);
        }
        return DIALOG_CTRL_D;
    }

    if (input_unsigned(info,"Enter info: \n") == INPUT_CTRL_D) {
        free(info);
        return DIALOG_CTRL_D;
    }

    Err_Dialog res = (add_el(tree, key, info) == FUNC_SUCCESS) ? DIALOG_SUCCESS : DIALOG_UNLUCK;
 
    free(info);
    return res;
}

Err_Dialog block_del(BiTree *tree) {
    if (tree == NULL) return DIALOG_UNLUCK;

    unsigned int key;
    if (input_unsigned(&key,"Enter key for delete: \n") == INPUT_CTRL_D) return DIALOG_CTRL_D;

    Err_Dialog res = (del_el(tree, key) == FUNC_SUCCESS) ? DIALOG_SUCCESS : DIALOG_UNLUCK;
    return res;
}

Err_Dialog block_traversing_BiTree(BiTree *tree) {
    if (tree == NULL) return DIALOG_UNLUCK;

    char* answer = readline("Use key limit? (y/n): ");
    if (!answer) return DIALOG_CTRL_D;
    
    int use_limit = 0;
    unsigned int limit = 0;
    
    if (tolower(answer[0]) == 'y') {
        free(answer);
        
        Err_Input status = input_unsigned(&limit, "Enter max key: ");
        if (status == INPUT_CTRL_D) return DIALOG_CTRL_D;
        use_limit = 1;
    } else {
        free(answer);
    }

    Err_Dialog res = (traversing_BiTree(tree, limit, use_limit, 0) == FUNC_SUCCESS) ? DIALOG_SUCCESS : DIALOG_UNLUCK;

    return res;
}

Err_Dialog block_search_to_key(BiTree *tree) {
    if (tree == NULL) return DIALOG_UNLUCK;

    unsigned int key;
    int seq_num = 0;
    if (input_unsigned(&key,"Enter key: ") == INPUT_CTRL_D) return DIALOG_CTRL_D;
    if (input_unsigned((unsigned int*)&seq_num,"Enter sequence number (0 for first): ") == INPUT_CTRL_D) return DIALOG_CTRL_D;
    else seq_num = 0;

    Node *result = search_to_key(tree, key, seq_num);

    if (result) {
        printf("Found: Key=%u, Info=%u\n", result->key, *(result->info));
        return DIALOG_SUCCESS;
    }
    printf("Not found\n");
    return DIALOG_UNLUCK;
}

Err_Dialog block_special_search(BiTree *tree) {
    if (!tree) return DIALOG_UNLUCK;

    int seq_num = 0;
    if (input_unsigned((unsigned int*)&seq_num,"Enter sequence number (0 for first): ") == INPUT_CTRL_D) return DIALOG_CTRL_D;

    if (seq_num == 0) seq_num = 1;

    Node *result = special_search(tree, seq_num);
    if (result) {
        printf("Minimal key: Key=%u, Info=%u\n", result->key, *(result->info));
        return DIALOG_SUCCESS;
    }
    printf("Element not found\n");
    return DIALOG_UNLUCK;
}

Err_Dialog block_output_tree(const BiTree *tree) {
    if (tree == NULL) return DIALOG_UNLUCK;
    Err_Dialog res = (output_tree(tree) == FUNC_SUCCESS) ? DIALOG_SUCCESS : DIALOG_UNLUCK;
    return res;
}

Err_Dialog block_graphical_output(const BiTree *tree) {
    if (!tree) return DIALOG_UNLUCK;
    
    printf("Generating tree visualization...\n");
    Err_Dialog res = (graphical_output(tree) == FUNC_SUCCESS) ? DIALOG_SUCCESS : DIALOG_UNLUCK;
    
    if(res == DIALOG_SUCCESS) {
        printf("Visualization created successfully.\n");
    } else {
        printf("Visualization creation failed.\n");
    }
    
    return res;
}


Err_Dialog block_import_to_txt(BiTree *tree) {
    if (!tree) return DIALOG_UNLUCK;

    char *filename = readline("Enter filename: ");
    if (!filename) return DIALOG_UNLUCK;

    Err_Dialog res = (import_to_txt(tree, filename) == FUNC_SUCCESS) ? DIALOG_SUCCESS : DIALOG_UNLUCK;
    free(filename);

    if (res == DIALOG_SUCCESS) {
        printf("Tree imported successfully\n");
    } else {
        printf("Error importing tree\n");
    }

    return res;
}

Err_Dialog block_timing(){
    choice();
    unsigned int choice;
    if (input_unsigned(&choice,"Enter the number on function: \n") == INPUT_CTRL_D) {
    	return DIALOG_CTRL_D;
    }
    printf("\n");
    
    switch(choice) {
    	case 1:
        	timing_add();
            break;
    
       	case 2:
            timing_del();
            break;
    
        case 3:
            timing_search();
            break;
    
        case 4:
            timing_traverse();
            break;
    
        default:
            printf("Invalid choice!\n");
	}

	return DIALOG_SUCCESS;
 
}
