// gcc -std=c17 -pedantic -Wall -Wextra -g -c -o mi.o mi.c
// gcc -o mi mi.o

#include <stdio.h>
#include <stdlib.h>
#include <stdarg.h> // For variadic arguments (...)
#include <string.h>

// Forward-declare Shape class and enum labels
typedef enum {
        CIRCLE,
        RECTANGLE,
        NUMKINDS
} ShapeKind;

typedef struct Shape Shape;

/* INTERFACES/INHERITED CLASSES for multiple inheritance */
struct OperableVTable {
        double (*area)(Shape *self);
};

typedef struct Operable {
        const struct OperableVTable *v_tbl;
} Operable;


struct MeasurableVTable {
        void (*identify)(Shape *self);
};

typedef struct Measurable {
        const struct MeasurableVTable *v_tbl;
} Measurable;

/* BASE Shape CLASS FULL DEFINITION */
struct Shape {
        ShapeKind kind;
        char* label;
        Operable op;
        Measurable id;
};


/* Shape DERIVED CLASSES for polymorphism */

// Circle subclass

typedef struct Circle {
        Shape base;     // "Parent" struct
        double radius;
} Circle;

// Circle methods

double circle_area(Shape* s) {
        Circle *c = (Circle*)s;
        return 3.1415926 * c->radius * c->radius;
}

static const struct OperableVTable CIRCLE_OP_VT = {
        .area = circle_area
};


void circle_identify(Shape* s) {
        printf("Circle %s:\n", s->label);
        // Double-check type and downcast to get dimensions
        if (s->kind == CIRCLE) {
                Circle *c = (Circle*)s;
                printf("  radius: %0.2f\n", c->radius);
        }
}

static const struct MeasurableVTable CIRCLE_ID_VT = {
        .identify = circle_identify
};


Shape* circle_new(double r) {   // Constructor
        Circle *c = malloc(sizeof(*c));
        if (!c) return NULL;
        c->base.kind = CIRCLE;
        // Use the appropriate area function
        c->base.op.v_tbl = &CIRCLE_OP_VT;
        c->base.id.v_tbl = &CIRCLE_ID_VT;
        c->radius = r;
        // return the address of base, which is also the Circle struct's base
        // address. This upcasts c to a Shape.
        return &c->base;
}


// Rectangle subclass

typedef struct Rectangle {
        Shape base;
        double length, width;
} Rectangle;

// Rectangle methods

double rectangle_area(Shape* s) {
        Rectangle *r = (Rectangle*)s;
        return r->length * r->width;
}

static const struct OperableVTable RECTANGLE_OP_VT = {
        .area = rectangle_area
};


void rectangle_identify(Shape* s) {
        printf("Rectangle %s:\n", s->label);
        // Double-check type and downcast to get dimensions
        if (s->kind == RECTANGLE) {
                Rectangle *r = (Rectangle*)s;
                printf("  length: %0.2f\n", r->length);
                printf("  width: %0.2f\n", r->width);
        }
}

static const struct MeasurableVTable RECTANGLE_ID_VT = {
        .identify = rectangle_identify
};


Shape* rectangle_new(double l, double w) {      // Constructor
        Rectangle *r = malloc(sizeof(*r));
        if (!r) return NULL;
        r->base.kind = RECTANGLE;
        // Use the appropriate area function
        r->base.op.v_tbl = &RECTANGLE_OP_VT;
        r->base.id.v_tbl = &RECTANGLE_ID_VT;
        r->length = l;
        r->width = w;
        // Upcast to a Shape like before and return
        return &r->base;
}

/* Shape BASE CLASS METHODS */

double shape_area(Shape* s) {   // A wrapper for cleaner call site
        return s->op.v_tbl->area(s);
}

void shape_identify(Shape* s) {
        s->id.v_tbl->identify(s);
        printf("  area: %0.2f\n", shape_area(s));
}

void shape_largerOf(Shape* s1, Shape* s2) {
        double a1 = shape_area(s1);
        double a2 = shape_area(s2);
        Shape *max = (a1 >= a2) ? s1 : s2;
        Shape *min = (max == s1) ? s2 : s1;
        printf("%s has greater area than %s\n", max->label, min->label);
}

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

int main() {
        // Summon three shapes
        Shape *s1 = shape_new("C1", CIRCLE, 1.5);
        Shape *s2 = shape_new("R1", RECTANGLE, 2.0, 1.8);
        Shape *s3 = shape_new("C2", CIRCLE, 2.4);

        // Individual polymorphic objects
        shape_identify(s1);
        shape_identify(s2);
        shape_identify(s3);
        printf("\n");

        // Polymorphic objects interacting
        shape_largerOf(s1,s2);
        shape_largerOf(s2,s3);
        shape_largerOf(s1,s3);

        // Cleanup
        shape_destroy(s1);
        shape_destroy(s2);
        shape_destroy(s3);
        return 0;
}
