#include "parg.h"


// forward list
struct parg_list{
    // length of the list
    int size;
    // defined in parg.h
    parg_node* head;
};

parg_list* parg_main_list = NULL;

parg_node* get_head(parg_list* list){
    if( NULL == list){
        return NULL;
    }
    return list->head;
}

parg_node* parg_append_back(parg_list* list, 
                            parg_node* node,
                            merrno_ec_t* alt,
                            merrno_use_global_t use_global){
    if( NULL == list ){
        return NULL;
    }
    parg_node* tmp;
    tmp = get_last_node(list->head, alt, use_global);
    if( NULL == list->head ){
        list->head = node;
        return node;
    }
    append_node(tmp, node, alt, use_global);
    return node;
}

parg_list* parg_init(int argc, 
                     char* argv[],
                     merrno_ec_t* alt,
                     merrno_use_global_t use_global){
    if( NULL != parg_main_list){
	return NULL;
    }

    parg_main_list  = malloc(sizeof(parg_list));

    if( NULL == parg_main_list ) {
        return NULL;
    }

    parg_main_list->head = NULL;

    int i = 0;

    parg_node* temp = NULL;
    
    for(; i < argc; i++){
        temp = create_node(i, 0, argv[i], alt, use_global);
        if ( NULL == parg_append_back(parg_main_list, temp, alt, use_global)){
            break;
        }
    }
    parg_main_list->size = i;
    return parg_main_list;
}

void free_parg(merrno_ec_t* alt,
               merrno_use_global_t use_global){
    if( NULL == parg_main_list ) { 
        return; 
    }
    else if( NULL == parg_main_list->head) {
        free(parg_main_list);
        return;
    }
    parg_node* tmp;
    while (parg_main_list->head != NULL) {
        tmp = get_node_next(parg_main_list->head, alt, use_global);
        free_node(parg_main_list->head, NULL, alt, use_global);
        parg_main_list->head = tmp;
    }
    free(parg_main_list->head);
    free(parg_main_list);
}
