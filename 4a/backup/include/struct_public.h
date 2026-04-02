#ifndef STRUCT
#define STRUCT

#include "macros_for_return.h"
#include <stdio.h>
#include "struct_private.h"

BiTree* create_BiTree();

Err_Func add_el(BiTree* tree,unsigned int key,unsigned int* info);

Err_Func del_el(BiTree* tree,unsigned int key);

Node* search_to_key(const BiTree* tree,unsigned int key, int seq_number);

Err_Func traversing_BiTree(const BiTree* tree, unsigned int limit, int use_limit, int silent_mode);

Node* special_search(const BiTree* tree,int seq_number);

Err_Func output_tree(const BiTree* tree);

Err_Func graphical_output();

Err_Func import_to_txt(BiTree* tree, const char* filename);

#endif

