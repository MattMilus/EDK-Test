#ifndef RENDERER_H
#define RENDERER_H

typedef SIZE UINT32;

#define HEIGHT   200
#define WIDTH    200

#include <Protocol/GraphicsOutput.h>

#include "primitives.h"
#include "matrix.h"

/*
============ ToDo List =============
Rendering should  follow  a pipeline
we put  in  triangles  and  retrieve
projected  triangles,  then  we  can
use these triangles in rasterization
as they come  with depth information

Implement:
    - Vertex  Shader
    - Fragment Shader
    - Rasterization

    - MVP Matrix
*/

enum ColorValues {
    Black = 0x000000, White   = 0xFFFFFF,
    Red   = 0xFF0000, Green   = 0x00FF00, Blue  = 0x0000FF,
    Cyan  = 0x00FFFF, Magenta = 0xFF00FF, Yellow  = 0xFFFF00,
};



typedef struct {
    VEC3FX pos;
    VEC3FX target;

    FX32 fov; // degrees
    FX32 nearPlane;
    FX32 farPlane;

    FX32 aspectRatio;
} Camera;

typedef struct {
    EFI_GRAPHICS_OUTPUT_PROTOCOL *Gop;

    UINT32 *Buffer; // For now just literal (UINT32*)(UINTN)Gop->Mode->FrameBufferBase;
    UINT32 Width;
    UINT32 Height;

    Camera camera;
} Frame; // Right now it's redundant to Gop, but in the future it will be used to store more information about the frame.

void DrawPixel(Frame *frame, VEC2I p, UINT32 color) {
    if (p.x < 0 || p.y < 0 ||
        (UINT32)p.x >= frame->Width || (UINT32)p.y >= frame->Height) {
        return;
    }
    frame->Buffer[(UINT32)p.y * frame->Width + (UINT32)p.x] = color;
}

void ClearScreen(Frame *frame, UINT32 color) {
    EFI_GRAPHICS_OUTPUT_BLT_PIXEL* pixel = (EFI_GRAPHICS_OUTPUT_BLT_PIXEL*)&color;
    frame->Gop->Blt(frame->Gop, pixel, EfiBltVideoFill, 0, 0, 0, 0, frame->Width, frame->Height, 0);
}

void DrawTriangle(Frame *frame, const Triangle *triangle, UINT32 color) {
    BoundingBox box;
    if (!GetBoundingBox(triangle, frame->camera.pos, &box)) return;

    if (box.min.x < 0) box.min.x = 0;
    if (box.min.y < 0) box.min.y = 0;
    if (box.max.x >= (INT32)frame->Width) box.max.x = (INT32)frame->Width - 1;
    if (box.max.y >= (INT32)frame->Height) box.max.y = (INT32)frame->Height - 1;

    for (INT32 y = box.min.y; y <= box.max.y; ++y) {
        for (INT32 x = box.min.x; x <= box.max.x; ++x) {
            VEC2FX p = { FxFromInt(x), FxFromInt(y) };
            if (InTriangle(triangle, p, frame->camera.pos)) {
                DrawPixel(frame, (VEC2I){ x, y }, color);
            }
        }
    }
}

typedef struct {
    VEC3FX *position;
    VEC4FX *color;
    UINT32 count;
} VertexBuffer;

typedef struct {
    VEC4FX *clipPosition;
    VEC4FX *color;
    UINT32 count;
} VertexOutputBuffer;

typedef struct {
    const MAT4FX *mvp;
} VertexUniforms;

typedef struct {
    VEC2I pixel;
    FX32 depth;
    VEC4FX color;   // interpolated from the triangle's vertices
} Fragment;

typedef struct {
    FX32 depth;
    VEC4FX color;
} FragmentOutput;

typedef BOOLEAN (*VertexShaderFn)(
    UINT32 vertexId,
    const VertexBuffer *input,
    const VertexUniforms *uniforms,
    VertexOutputBuffer *output
);

typedef BOOLEAN (*FragmentShaderFn)(
    UINT32 fragmentId,
    const Fragment *input,
    FragmentOutput *output
);

typedef struct {
    VertexShaderFn run;
    const VertexUniforms *uniforms;
} VertexShader;

typedef struct {
    FragmentShaderFn run;
} FragmentShader;

typedef void (*VertexShaderFn)(
    UINT32 vertexId,
    const VertexBuffer *input,
    VertexOutputBuffer *output,
    const VertexUniforms *uniforms
);

typedef void (*FragmentShaderFn)(
    UINT32 fragmentId,
    const FragmentBuffer *input,
    Frame *target
);

#endif // RENDERER_H