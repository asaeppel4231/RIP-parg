#ifndef PARG_H
#define PARG_H

#include <stdlib.h>
#include <string.h>
#include <stdio.h>

#include "nodes/parg_nodes.h"

typedef struct parg_list parg_list;

extern parg_list* parg_main_list;

parg_node* get_head(parg_list* list);

parg_node* parg_append_back(parg_list* list, 
                            parg_node* node,
                            merrno_ec_t* alt,
                            merrno_use_global_t use_global);

parg_list* parg_init(int argc, 
                     char* argv[],
                     merrno_ec_t* alt,
                     merrno_use_global_t use_global);

void free_parg(merrno_ec_t* alt,
               merrno_use_global_t use_global);

#endif /* PARG_H */
