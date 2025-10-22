#include "scope.h"
#include <stdlib.h>

static int __next_scope_id = 0;

Scope *create_child_scope(Scope *parent) {
    Scope *scope = (Scope *)malloc(sizeof(Scope));
    scope->id = __next_scope_id++;
    scope->parent = parent;
    return scope;
}