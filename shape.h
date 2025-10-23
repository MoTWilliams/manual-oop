#ifndef SHAPE_H
#define SHAPE_H

#include <stdarg.h> // For variadic arguments (...)

#include "operable.h"
#include "measurable.h"

typedef enum {
        CIRCLE,
        RECTANGLE,
        NUMKINDS
} ShapeKind;

typedef struct Shape {
        ShapeKind kind;
        char* typeName;
        char* label;
        Operable op;
        Measurable id;
} Shape;

double shape_area(Shape* s);
void shape_identify(Shape* s);
void shape_largerOf(Shape* s1, Shape* s2);

Shape* shape_new(char* label, ShapeKind kind, ...);
void shape_destroy(Shape* s);

#endif