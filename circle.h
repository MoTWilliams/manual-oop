#ifndef CIRCLE_H
#define CIRCLE_H

#include "shape.h"

typedef struct Operable Operable;
typedef struct Measurable Measurable;

typedef struct Circle {
        Shape base;     // "Parent" struct
        double radius;
} Circle;

double circle_area(Operable* parent);
void circle_identify(Measurable* parent);
Shape* circle_new(double r);

#endif