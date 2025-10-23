#ifndef RECTANGLE_H
#define RECTANGLE_H

#include "shape.h"

typedef struct Operable Operable;
typedef struct Measurable Measurable;

typedef struct Rectangle {
        Shape base;
        double length, width;
} Rectangle;

double rectangle_area(Operable* parent);
void rectangle_identify(Measurable* parent);
Shape* rectangle_new(double l, double w);

#endif