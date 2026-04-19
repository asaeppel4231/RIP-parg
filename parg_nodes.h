#ifndef PARG_NODES_H
#define PARG_NODES_H

#include <stdlib.h>

#include "merrno.h"

#include "parg_node.h"

#define ISNULL(x) ( NULL == (x) )

parg_node* append_node(parg_node* node, 
                       parg_node* insert,
                       merrno_ec_t* alt,
                       merrno_use_global_t use_global);

parg_node* detach_node(parg_node* node,
                       merrno_ec_t* alt,
                       merrno_use_global_t use_global);

parg_node* delete_node(parg_node* node,
                       merrno_ec_t* alt,
                       merrno_use_global_t use_global);

parg_node* get_last_node(parg_node* list,
                         merrno_ec_t* alt,
                         merrno_use_global_t use_global);
//parg_node* search_node_by_iargv(parg_node* list, int index_argv);

#endif /* PARG_NODES_H */
