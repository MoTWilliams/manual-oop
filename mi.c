#include <stdio.h>

#include "shape.h"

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
