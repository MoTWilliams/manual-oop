#include <stdio.h>
#include <stdlib.h>

#include "shape.h"

double shape_area(Shape* s) {   // A wrapper for cleaner call site
        return s->op.v_tbl->area(&s->op);
}

void shape_identify(Shape* s) {
        printf("%s %s:\n", s->typeName, s->label);
        s->id.v_tbl->identify(&s->id);
        printf("  area: %0.2f\n", shape_area(s));
}

void shape_largerOf(Shape* s1, Shape* s2) {
        double a1 = shape_area(s1);
        double a2 = shape_area(s2);
        Shape *max = (a1 >= a2) ? s1 : s2;
        Shape *min = (max == s1) ? s2 : s1;
        printf("%s has greater area than %s\n", max->label, min->label);
}

Shape* circle_new(double r);
Shape* rectangle_new(double l, double w);

Shape* shape_new(char* label, ShapeKind kind, ...) {    // Constructor
        Shape *s = NULL;

        // Call the right constructor
        va_list ap;
        va_start(ap, kind);
        switch(kind) {
                case CIRCLE:
                        s = circle_new(va_arg(ap,double));
                        break;
                default:
                        s = rectangle_new(
                                va_arg(ap,double),va_arg(ap,double)
                        );
                        break;
        }
        va_end(ap);

        // Set the label
        s->label = label;

        // Return the new polymorphic Shape
        return s;
}

void shape_destroy(Shape* s) {  // Destructor
        free(s);
}