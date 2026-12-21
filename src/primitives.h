#ifndef PRIMITIVES_H
#define PRIMITIVES_H

#include <Uefi.h>

#define INVALID 0xFFFFFFFF

#define FX_SHIFT 16
typedef INT32 FX32;

#define FX_ONE ((FX32)1 << FX_SHIFT)

FX32 FxFromInt(INT32 value) {
    return (FX32)((INT64)value * FX_ONE);
}

INT32 FxToInt(FX32 value) {
    return value / FX_ONE;
}

INT32 FxFloorToInt(FX32 value) {
    INT32 integer = value / FX_ONE;
    if (value < 0 && value % FX_ONE != 0) {
        --integer;
    }
    return integer;
}

INT32 FxCeilToInt(FX32 value) {
    INT32 integer = value / FX_ONE;
    if (value > 0 && value % FX_ONE != 0) {
        ++integer;
    }
    return integer;
}

FX32 FxMul(FX32 a, FX32 b) {
    return (FX32)(((INT64)a * b) / FX_ONE);
}

FX32 FxDiv(FX32 numerator, FX32 denominator) {
    return (FX32)(((INT64)numerator * FX_ONE) / denominator);
}

typedef struct {
    INT32 x;
    INT32 y;
} VEC2I;

typedef struct {
    FX32 x;
    FX32 y;
} VEC2FX;

typedef struct {
    FX32 x;
    FX32 y;
    FX32 z;
} VEC3FX;

typedef struct {
    FX32 x;
    FX32 y;
    FX32 z;
    FX32 w;
} VEC4FX;

BOOLEAN ProjectPoint(VEC3FX point, VEC3FX cameraPos, VEC3FX *projected) {
    FX32 depth = point.z - cameraPos.z;
    if (depth <= 0) return FALSE;

    projected->x = cameraPos.x + FxDiv(point.x - cameraPos.x, depth);
    projected->y = cameraPos.y + FxDiv(point.y - cameraPos.y, depth);
    projected->z = point.z;
    return TRUE;
}

typedef struct {
    VEC3FX p[3];
} Triangle;



typedef struct {
    VEC2I min;
    VEC2I max;
} BoundingBox;

BOOLEAN GetBoundingBox(const Triangle *triangle, VEC3FX cameraPos, BoundingBox *box) {
    VEC3FX projected;
    if (!ProjectPoint(triangle->p[0], cameraPos, &projected)) return FALSE;

    box->min.x = FxFloorToInt(projected.x);
    box->min.y = FxFloorToInt(projected.y);
    box->max.x = FxCeilToInt(projected.x);
    box->max.y = FxCeilToInt(projected.y);

    for (UINT32 i = 1; i < 3; ++i) {
        if (!ProjectPoint(triangle->p[i], cameraPos, &projected)) return FALSE;

        INT32 minX = FxFloorToInt(projected.x);
        INT32 minY = FxFloorToInt(projected.y);
        INT32 maxX = FxCeilToInt(projected.x);
        INT32 maxY = FxCeilToInt(projected.y);

        if (minX < box->min.x) box->min.x = minX;
        if (minY < box->min.y) box->min.y = minY;
        if (maxX > box->max.x) box->max.x = maxX;
        if (maxY > box->max.y) box->max.y = maxY;
    }

    return TRUE;
}

BOOLEAN InTriangle(const Triangle *triangle, VEC2FX point, VEC3FX cameraPos) {
    for (UINT32 i = 0; i < 3; ++i) {
        VEC3FX p1;
        VEC3FX p2;
        if (!ProjectPoint(triangle->p[i], cameraPos, &p1) ||
            !ProjectPoint(triangle->p[(i + 1) % 3], cameraPos, &p2)) {
            return FALSE;
        }

        FX32 crossProduct =
            FxMul(p2.x - p1.x, point.y - p1.y) -
            FxMul(p2.y - p1.y, point.x - p1.x);
        if (crossProduct < 0) return FALSE;
    }
    return TRUE;
}

#endif // PRIMITIVES_H
