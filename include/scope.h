#ifndef _SCOPE_H_
#define _SCOPE_H_



typedef struct Scope Scope;
struct Scope{
    int id;
    Scope *parent;
} ;

Scope *create_child_scope(Scope *parent);

#endif /* _SCOPE_H_ */