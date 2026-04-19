/**
 * @file parg_node.h
 * @brief Some Node utilities for parg - header.
 * @author asaeppel4231
 * @version 0.1
 * @note If I say Node, I mean ::parg_node
 */
#ifndef PARG_NODE_H
#define PARG_NODE_H

#include <stdlib.h>
#include <stdio.h>

#include "merrno.h"

typedef struct parg_node parg_node;

/**
 * @enum Node_Compare_Result
 * @brief Result codes for comparing two nodes.
 *
 * This enumeration defines the possible outcomes when comparing
 * two ::parg_node objects.
 */
typedef enum Node_Compare_Result {
    NODE_UNKNOWN=-2,               /**< Cannot compare, maybe an error occured? */
    NODE_NO_EQUAL=-1,              /**< No fields are equal */
    NODE_EXACT_EQUAL=0,            /**< All fields are equal */
    NODE_O_IARGV_EQUAL,            /**< Only index_argv fields are equal */
    NODE_O_RETCODE_EQUAL,          /**< Only retcode fields are equal */
    NODE_O_ARG_EQUAL,              /**< Only arg pointers are equal */
    NODE_IARGV_AND_RETCODE_EQUAL,  /**< index_argv and retcode are equal */
    NODE_IARGV_AND_ARG_EQUAL,      /**< index_argv and arg are equal */
    NODE_RETCODE_AND_ARG_EQUAL     /**< retcode and arg are equal */
} Node_Compare_Result;

/**
 * @typedef parg_node_free_func
 * @brief Function type for freeing a node's argument.
 *
 * This type defines a function pointer that takes a single `void*` argument
 * and returns nothing. It is typically used in ::free_node to release the
 * memory of the `arg` element inside a node.
 *
 * @see free_node
 */
typedef void (*parg_node_free_func)(void*);

#define ISNULL(x) ( NULL == (x) )

/**
 * @brief Prints a Node.
 * @param node A pointer to a parg_node struct
 * @see parg_node
 */
void       print_node(parg_node* node,
                      merrno_ec_t* alt, 
                      merrno_use_global_t use_global);

/**
 * @brief Creates a Node.
 * @param index_argv Number of the index in argv[]
 * @param retcode Return number if it is found in the list 
 * @param arg A pointer to a string
 * @return A pointer to a parg_node struct.
 * @see parg_node
 */
parg_node* create_node(int index_argv, 
                       int retcode, 
                       char* arg,
                       merrno_ec_t* alt, 
                       merrno_use_global_t use_global);

/**
 * @brief Frees a node and (optionally) its argument.
 *
 * If @p node is not NULL, this function calls @p free_func on the node's
 * @c arg (if @p free_func is not NULL), then frees the node itself.
 * It sets the merrno variable alt (or the global merrno variable, specified by @p use_global ).
 * @param node Pointer to the node to free. May be NULL.
 * @param free_func Function used to free the node's @c arg element
 *        (e.g. ::free). May be NULL to skip freeing @c arg.
 * @param alt The alternative Error Code variable, if use_global is 0.
 * @param use_global Specifies if the global variable is used or not.
 * 1 means it is used, 0 means alt is used.
 * @warning Do not pass ::free for @p free_func if the node's @c arg points to
 *          stack memory. Only use @p free_func for heap-allocated data.
 * @see parg_node_free_func
 * @see parg_node
 * @see merrno_ec_t
 * @see merrno_use_global_t
 */
void free_node(parg_node* node, 
               parg_node_free_func free_func, 
               merrno_ec_t* alt, 
               merrno_use_global_t use_global);

/**
 * @brief Compares 2 Nodes.
 * @param node1 The first node to compare with the second node
 * @param node2 The second node
 * @return A Node_Compare_Result value. The meanings of the values are in
 * the documentation of Node_Compare_Result.
 * @see parg_node
 * @see Node_Compare_Result
 */
Node_Compare_Result compare_node(parg_node* node1, 
                                 parg_node* node2,
                                 merrno_ec_t* alt, 
                                 merrno_use_global_t use_global);

/**
 * @brief Copies an initialized Node's variables into another initialized Node's variables.
 * @param destination The destination Node, where the variables of source are stored in
 * @param source      The source Node
 * @return An integer. The meanings of the return value are:
 * -  0 -> Copying succesfully
 * - -1 -> destination or source (or both) are pointers to NULL.
 * @see parg_node
 */
int        copy_node(parg_node* destination, 
                     parg_node* source,
                     merrno_ec_t* alt, 
                     merrno_use_global_t use_global);

/**
 * @brief Gets the index_argv variable of a Node.
 * @param node The Node which index_argv value is returning
 * @return An integer. The meanings of the return value are:
 * - 0 or other (exclude -1) -> The value of node's index_argv
 * - -1                      -> node is NULL
 * @see parg_node
 */
int        get_node_index_argv(parg_node* node,
                               merrno_ec_t* alt, 
                               merrno_use_global_t use_global);

/**
 * @brief Gets the retcode variable of a Node.
 * @param node The Node which retcode value is returning
 * @return An integer. The meanings of the return value are:
 * - 0 or other (exclude -1) -> The value of node's retcode
 * - -1                      -> node is NULL
 * @see parg_node
 */
int        get_node_retcode(parg_node* node,
                            merrno_ec_t* alt, 
                            merrno_use_global_t use_global);

/**
 * @brief Gets the arg pointer of a Node.
 * @param node The Node which arg pointer is returning
 * @return A pointer to a char. The meanings of the pointer's pointed memory are:
 * -Any memory address (exclude NULL) -> The pointer to the memory address where the arg pointer is pointing to 
 * -NULL                              -> node is NULL or node's arg pointer is pointing to NULL
 * @see parg_node
 */
char*      get_node_arg(parg_node* node,
                        merrno_ec_t* alt, 
                        merrno_use_global_t use_global);

/**
 * @brief Gets the next pointer of a Node.
 * @param node The Node which next pointer returning
 * @return A pointer to node's next struct. The meanings of the return value are:
 * -Any memory address (exclude NULL) -> The pointer to the memory address where the arg pointer is pointing to 
 * -NULL                              -> node is NULL or node's next pointer is pointing to NULL
 * @see parg_node
 */
parg_node* get_node_next(parg_node* node,
                         merrno_ec_t* alt, 
                         merrno_use_global_t use_global);

/**
 * @brief Sets the index_argv variable of a Node.
 * @param node The Node which index_argv value is setting to index_argv's value
 * @param index_argv The index_argv value
 * @return An integer. The meanings of the return value are:
 * - 0  -> The value was succesfully set
 * - -1 -> node is NULL or retcode is -1
 * @see parg_node
 */
int        assign_node_index_argv(parg_node* node, 
                                  int index_argv,
                                  merrno_ec_t* alt, 
                                  merrno_use_global_t use_global);

/**
 * @brief Sets the retcode variable of a Node.
 * @param node The Node which retcode value is setting to retcode's value
 * @param retcode The retcode value
 * @return An integer. The meanings of the return value are:
 * - 0  -> The value was succesfully set
 * - -1 -> node is NULL or retcode is -1
 * @see parg_node
 */
int        assign_node_retcode(parg_node* node, 
                               int retcode,
                               merrno_ec_t* alt, 
                               merrno_use_global_t use_global);

/**
 * @brief Sets the arg pointer of a Node.
 * @param node The Node which arg pointer is setting to arg
 * @param arg The arg pointer
 * @return An integer. The meanings of the return value are:
 * - 0  -> The value was succesfully set
 * - -1 -> node is NULL or retcode is -1
 * @see parg_node
 */
int        assign_node_arg(parg_node* node, 
                           char* arg,
                           merrno_ec_t* alt, 
                           merrno_use_global_t use_global);

/**
 * @brief Sets the next pointer of a Node.
 * @param node The Node which next pointer is setting to next
 * @param next The next pointer
 * @return An integer. The meanings of the return value are:
 * - 0  -> The value was succesfully set
 * - -1 -> node is NULL or retcode is -1
 * @see parg_node
 */
int        assign_node_next(parg_node* node, 
                            parg_node* next,
                            merrno_ec_t* alt, 
                            merrno_use_global_t use_global);

#endif /* PARG_NODE */
