#include <stdio.h>
#include <stdlib.h>

#include "circle.h"

double circle_area(Operable* parent) {
        Circle *c = (Circle*)parent->owner;     // follow the backpointer
        return 3.1415926 * c->radius * c->radius;
}

static const struct OperableVTable CIRCLE_OP_VT = {
        .area = circle_area
};


void circle_identify(Measurable* parent) {
        Circle *c = (Circle*)parent->owner;
        printf("  radius: %0.2f\n", c->radius);
}

static const struct MeasurableVTable CIRCLE_ID_VT = {
        .identify = circle_identify
};


Shape* circle_new(double r) {   // Constructor
        Circle *c = malloc(sizeof(*c));
        if (!c) return NULL;
        
        // Set kind labels
        c->base.kind = CIRCLE;
        c->base.typeName = "Circle";

        // Use the appropriate area function
        c->base.op.v_tbl = &CIRCLE_OP_VT;
        c->base.op.owner = c;   // backpointer to the parent struct

        // Use the appropriate identify function
        c->base.id.v_tbl = &CIRCLE_ID_VT;
        c->base.id.owner = c;

        c->radius = r;
        // return the address of base, which is also the Circle struct's base
        // address. This upcasts c to a Shape.
        return &c->base;
}