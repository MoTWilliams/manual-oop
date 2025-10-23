#ifndef OPERABLE_H
#define OPERABLE_h

typedef struct Operable {
        const struct OperableVTable *v_tbl;
        void *owner;
} Operable;

struct OperableVTable {
        double (*area)(Operable *self);
};

#endif