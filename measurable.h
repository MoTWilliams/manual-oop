#ifndef MEASURABLE_H
#define MEASURABLE_H

typedef struct Measurable {
        const struct MeasurableVTable *v_tbl;
        void* owner;
} Measurable;

struct MeasurableVTable {
        void (*identify)(Measurable *self);
};

#endif