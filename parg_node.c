/**
 * @file parg_node.c
 * @brief Some Node utilities for parg - implementation.
 * @author asaeppel4231
 * @version 0.1
 */
#include "parg_node.h"

/**
 * @struct parg_node
 * @brief A node for an argv argument.
 *
 * This struct represents a single argument in the argv list.
 * It stores the index, return code, the argument string,
 * and a pointer to the next node in the linked list.
 */
struct parg_node{
    int index_argv; /**< Index in char* argv[] of the main function */
    int retcode; /**< return code used during parsing */
    char* arg; /**< argument's ASCII data */

    parg_node* next; /**< pointer to the next node for a forward list */
};

/**
 * @struct Node_Compare_Temp
 * @brief A temporary node compare struct for compare_node.
 */
typedef struct Node_Compare_Temp{
    unsigned int iargv_equal:1;   /**< The index in the argv values of both nodes are equal (0=no, 1=yes)*/
    unsigned int retcode_equal:1; /**< The returncode during parsing of both nodes are equal (0=no, 1=yes)*/
    unsigned int arg_equal:1;     /**< The arg pointers both nodes are equal (0=no, 1=yes)*/
    /*Padding*/
    unsigned int :5;
}Node_Compare_Temp;

void       print_node(parg_node* node,
                      merrno_ec_t* alt, 
                      merrno_use_global_t use_global){
    SET_MERRNO_AND_RETURN_VOID_IF_NULL(node, alt, use_global);
    printf("### DATA OF NODE ###\n" \
           "Node Address: %p\n"\
           "Node's index_argv: %d\n" \
           "Node's retcode: %d\n" \
           "Node's arg's Address: %p\n"
           "Node's next Node's Address: %p\n", \
           node, \
           node->index_argv, \
           node->retcode, \
           node->arg,
           node->next \
    );
    set_merrno(MERRNO_EC_OK, alt, use_global);
}

parg_node* create_node(int index_argv, 
                       int retcode, 
                       char* arg,
                       merrno_ec_t* alt, 
                       merrno_use_global_t use_global){
    parg_node* result = malloc(sizeof(parg_node));
    SET_MERRNO_AND_RETURN_IF_MALLOC_FAILED(result, NULL, alt, use_global);
    result->index_argv = index_argv;
    result->retcode = retcode;
    result->arg = arg;   /**< Set the start address of result->arg to the given "arg"'s start address, more isn't needed because the string is zero-terminating */
    result->next = NULL; /**< Set the next node to NULL so we cannot start a too deep recursion / infinite loop */

    set_merrno(MERRNO_EC_OK, alt, use_global);
    return result;
}

void free_node(parg_node* node, 
               parg_node_free_func free_func, 
               merrno_ec_t* alt, 
               merrno_use_global_t use_global){
    SET_MERRNO_AND_RETURN_VOID_IF_NULL(node, alt, use_global);
    if( !ISNULL(free_func)){
        free_func(node->arg);
    }
    free(node);
    set_merrno(MERRNO_EC_OK, alt, use_global);
}

Node_Compare_Result compare_node(parg_node* node1, 
                                 parg_node* node2,
                                 merrno_ec_t* alt, 
                                 merrno_use_global_t use_global){
    SET_MERRNO_AND_RETURN_IF_NULL(node1, NODE_UNKNOWN, alt, use_global);
    SET_MERRNO_AND_RETURN_IF_NULL(node2, NODE_UNKNOWN, alt, use_global);
    Node_Compare_Temp temp;
    temp.iargv_equal = 0;
    temp.retcode_equal = 0;
    temp.arg_equal = 0;
    if( get_node_index_argv(node1, alt, use_global) == get_node_index_argv(node2, alt, use_global)){
        temp.iargv_equal = 1;
    }
    if( get_node_retcode(node1, alt, use_global) == get_node_retcode(node2, alt, use_global)){
        temp.retcode_equal = 1;
    }
    if( (get_node_arg(node1, alt, use_global) == get_node_arg(node2, alt, use_global)) && (!ISNULL(get_node_arg(node1, alt, use_global)) && !ISNULL(get_node_arg(node2, alt, use_global)))){
        temp.arg_equal = 1;
    }
    set_merrno(MERRNO_EC_OK, alt, use_global); /**< No more Errors can be occuring */
    if (temp.iargv_equal == 1) {
        if (temp.retcode_equal == 1) {
            if (temp.arg_equal == 1) {
                return NODE_EXACT_EQUAL;
            }
            return NODE_IARGV_AND_RETCODE_EQUAL;
        }
        if (temp.arg_equal == 1) {
            return NODE_IARGV_AND_ARG_EQUAL;
        }
        return NODE_O_IARGV_EQUAL;
    }
    else if (temp.retcode_equal == 1) {
        if (temp.arg_equal == 1) {
            return NODE_RETCODE_AND_ARG_EQUAL;
        }
        return NODE_O_RETCODE_EQUAL;
    }
    else if (temp.arg_equal == 1) {
        return NODE_O_ARG_EQUAL;
    }
    return NODE_NO_EQUAL;
}

int        copy_node(parg_node* destination, 
                     parg_node* source,
                     merrno_ec_t* alt, 
                     merrno_use_global_t use_global){
    SET_MERRNO_AND_RETURN_IF_NULL(destination, -2, alt, use_global); /**< Make sure, that destination isn't NULL */
    SET_MERRNO_AND_RETURN_IF_NULL(source, -2, alt, use_global);      /**< Make sure, that source isn't NULL */

    SET_MERRNO_AND_RETURN_IF_COND_FAILED(destination != source, MERRNO_EC_INV_ARG, -1, alt, use_global); /**< Make sure, that destination doesn't point to the memory location, where source is pointing, too */
    
    destination->index_argv = source->index_argv;
    destination->retcode = source->retcode;
    destination->arg = source->arg;
    destination->next = source->next;

    set_merrno(MERRNO_EC_OK, alt, use_global);
    return 0;
}

int        get_node_index_argv(parg_node* node,
                               merrno_ec_t* alt, 
                               merrno_use_global_t use_global){
    SET_MERRNO_AND_RETURN_IF_NULL(node, -1, alt, use_global);
    set_merrno(MERRNO_EC_OK, alt, use_global);
    return node->index_argv;
}

int        get_node_retcode(parg_node* node,
                               merrno_ec_t* alt, 
                               merrno_use_global_t use_global){
    SET_MERRNO_AND_RETURN_IF_NULL(node, -1, alt, use_global);
    set_merrno(MERRNO_EC_OK, alt, use_global);
    return node->retcode;
}

char*      get_node_arg(parg_node* node,
                               merrno_ec_t* alt, 
                               merrno_use_global_t use_global){
    SET_MERRNO_AND_RETURN_IF_NULL(node, NULL, alt, use_global);
    set_merrno(MERRNO_EC_OK, alt, use_global);
    return node->arg;
}
parg_node* get_node_next(parg_node* node,
                         merrno_ec_t* alt, 
                         merrno_use_global_t use_global){
    SET_MERRNO_AND_RETURN_IF_NULL(node, NULL, alt, use_global);
    set_merrno(MERRNO_EC_OK, alt, use_global);
    return node->next;
}

int        assign_node_index_argv(parg_node* node, 
                                  int index_argv,
                                  merrno_ec_t* alt, 
                                  merrno_use_global_t use_global){
    SET_MERRNO_AND_RETURN_IF_NULL(node, -1, alt, use_global);
    node->index_argv = index_argv;
    set_merrno(MERRNO_EC_OK, alt, use_global);
    return 0;
}

int        assign_node_retcode(parg_node* node, 
                               int retcode,
                               merrno_ec_t* alt, 
                               merrno_use_global_t use_global){
    SET_MERRNO_AND_RETURN_IF_NULL(node, -1, alt, use_global);
    node->retcode = retcode;
    set_merrno(MERRNO_EC_OK, alt, use_global);
    return 0;
}

int        assign_node_arg(parg_node* node, 
                           char* arg,
                           merrno_ec_t* alt, 
                           merrno_use_global_t use_global){
    SET_MERRNO_AND_RETURN_IF_NULL(node, -1, alt, use_global);
    node->arg = arg;
    set_merrno(MERRNO_EC_OK, alt, use_global);
    return 0;
}

int        assign_node_next(parg_node* node, 
                            parg_node* next,
                            merrno_ec_t* alt, 
                            merrno_use_global_t use_global){
    SET_MERRNO_AND_RETURN_IF_NULL(node, -1, alt, use_global);
    node->next = next;
    set_merrno(MERRNO_EC_OK, alt, use_global);
    return 0;
}