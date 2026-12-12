typedef char *elem_t;
#include "Library.h"

struct Tree_node_t {
    elem_t       value;
    Tree_node_t *left;
    Tree_node_t *right;
    Tree_node_t *parent;
    ssize_t      root_dist;
};