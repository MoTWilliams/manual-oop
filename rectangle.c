#include <stdio.h>
#include <stdlib.h>

#include "rectangle.h"

double rectangle_area(Operable* parent) {
        Rectangle *r = (Rectangle*)parent->owner;
        return r->length * r->width;
}

static const struct OperableVTable RECTANGLE_OP_VT = {
        .area = rectangle_area
};

void rectangle_identify(Measurable* parent) {
        Rectangle *r = (Rectangle*)parent->owner;
        printf("  length: %0.2f\n", r->length);
        printf("  width: %0.2f\n", r->width);
}

static const struct MeasurableVTable RECTANGLE_ID_VT = {
        .identify = rectangle_identify
};


Shape* rectangle_new(double l, double w) {      // Constructor
        Rectangle *r = malloc(sizeof(*r));
        if (!r) return NULL;

        // Set type labels
        r->base.kind = RECTANGLE;
        r->base.typeName = "Rectangle";

        // Use the appropriate area function
        r->base.op.v_tbl = &RECTANGLE_OP_VT;
        r->base.op.owner = r;

        // Use the appropriate area function
        r->base.id.v_tbl = &RECTANGLE_ID_VT;
        r->base.id.owner = r;

        r->length = l;
        r->width = w;
        // Upcast to a Shape like before and return
        return &r->base;
}