#ifndef PRIMITIVES_H
#define PRIMITIVES_H

#include <Uefi.h>

typedef struct {
    INT32 x;
    INT32 y;
} Point;

typedef struct {
    INT32 x;
    INT32 y;
    INT32 z;
} Point3D;

//z is still used for depth
Point3D projectPoint(Point3D p, Point3D cameraPos) {
    if (p.z == 0) return (Point3D){ .x = 0, .y = 0, .z = 0 };
    return (Point3D){
        (p.x - cameraPos.x) / (p.z - cameraPos.z),
        (p.y - cameraPos.y) / (p.z - cameraPos.z),
        p.z
    };
}

// ToDo: Triangle2D?

typedef struct {
    Point3D p[3];
} Triangle;

typedef struct {
    Triangle triangles[16];
} Model;

typedef struct {
    Point min;
    Point max;
} BoundingBox;

BoundingBox getBoundingBox(const Triangle *triangle, Point3D cameraPos) {
    // Essentially "false"
    BoundingBox box = { .min = {1, 1}, .max = {-1, -1} }; 

    for (int i = 0; i < 3; i++) {
        Point3D p = projectPoint(triangle->p[i], cameraPos);

        if (p.x < box.min.x) box.min.x = p.x;
        else if (p.x > box.max.x) box.max.x = p.x;

        if (p.y < box.min.y) box.min.y = p.y;
        else if (p.y > box.max.y) box.max.y = p.y;
    }

    return box;
}

BOOLEAN inTriangle(const Triangle *triangle, Point p, Point3D cameraPos) {
    for(UINT32 i = 0; i < 3; ++i) {
        Point3D p1 = projectPoint(triangle->p[i], cameraPos);
        Point3D p2 = projectPoint(triangle->p[(i + 1) % 3], cameraPos);

        INT32 crossProduct = (p2.x - p1.x) * (p.y - p1.y) - (p2.y - p1.y) * (p.x - p1.x);
        if (crossProduct < 0) return FALSE;
    }
    return TRUE;
}

#endif // PRIMITIVES_H