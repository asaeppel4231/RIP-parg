#include "parg_nodes.h"

parg_node* append_node(parg_node* node, 
                       parg_node* insert,
                       merrno_ec_t* alt,
                       merrno_use_global_t use_global){
    return assign_node_next(node, insert, alt, use_global) == 0 ? insert : NULL;
}

// detach node->next
parg_node* detach_node(parg_node* node,
                       merrno_ec_t* alt,
                       merrno_use_global_t use_global){
    parg_node* free_ptr = get_node_next(node, alt, use_global);
    parg_node* new_ptr  = get_node_next(free_ptr, alt, use_global);

    assign_node_next(node, new_ptr, alt, use_global);
    free(free_ptr);

    return new_ptr;
}

parg_node* delete_node(parg_node* node,
                       merrno_ec_t* alt,
                       merrno_use_global_t use_global){
    parg_node* free_ptr = get_node_next(node, alt, use_global);
    copy_node(node, free_ptr, alt, use_global);
    free_node(free_ptr, NULL, alt, use_global);
    return NULL;
}

parg_node* get_last_node(parg_node* list,
                         merrno_ec_t* alt,
                         merrno_use_global_t use_global){
    if ( NULL == list ){
        return NULL;
    }
    parg_node* temp = list;
    while(get_node_next(temp, alt, use_global) != NULL){
        temp = get_node_next(temp, alt, use_global);
    }
    return temp;
}
/*
parg_node* search_node_by_iargv(parg_node* node, int index_argv){
    parg_node* result = node;
    while( NULL != result) {
        if(get_node_index_argv(result) == index_argv){
            return result;
        }else{
            result = get_node_next(result);
        }
    }
    return NULL;
}*/