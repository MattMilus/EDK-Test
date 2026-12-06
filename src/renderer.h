#ifndef RENDERER_H
#define RENDERER_H

#define CAPACITY 256
#define HEIGHT   200
#define WIDTH    200

#include <Protocol/GraphicsOutput.h>

#include "primitives.h"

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
    Point3D pos;

    // not useful until matrices are implemented
    Point3D targetPos;
    UINT32 fov; // degrees
} Camera;

typedef struct {
    Point3D vertexBuffer[CAPACITY];
    UINT32  indexBuffer[CAPACITY];
} dataBuffer;

typedef struct {
    size_t verticeCount;
    Point3D projectedVertices[CAPACITY];

    size_t indiceCount;
    UINT32  indexBuffer[CAPACITY];
} vertexShader;

typedef struct {
    UINT32 Buffer[HEIGHT * WIDTH];
} fragmentShader;

vertexShader createVertexShader(const dataBuffer* inputData) {
    return {};
}

fragmentShader createFragmentShader(const vertexShader* inputData) {
    return {};
}

typedef struct {
    EFI_GRAPHICS_OUTPUT_PROTOCOL *Gop;

    UINT32 *Buffer; // For now just literal (UINT32*)(UINTN)Gop->Mode->FrameBufferBase;
    UINT32 Width;
    UINT32 Height;

    Camera camera;
} Frame; // Right now it's redundant to Gop, but in the future it will be used to store more information about the frame.

void drawPixel(Frame *frame, Point p, UINT32 color) {
    if (p.x >= frame->Width || p.y >= frame->Height) return;
    frame->Buffer[p.y * frame->Width + p.x] = color;
}

// I imagine Gop->Blt to draw a horizontal line more efficiently than a vertical one but I need to do more research on this
void drawStride(Frame *frame, Point p, UINT32 width, UINT32 height, UINT32 color) {
    EFI_GRAPHICS_OUTPUT_BLT_PIXEL* pixel = (EFI_GRAPHICS_OUTPUT_BLT_PIXEL*)&color;
    frame->Gop->Blt(frame->Gop, pixel, EfiBltVideoFill, 0, 0, p.x, p.y, width, height, 0);
}

void clearScreen(Frame *frame, UINT32 color) {
    EFI_GRAPHICS_OUTPUT_BLT_PIXEL* pixel = (EFI_GRAPHICS_OUTPUT_BLT_PIXEL*)&color;
    frame->Gop->Blt(frame->Gop, pixel, EfiBltVideoFill, 0, 0, 0, 0, frame->Width, frame->Height, 0);
}

void drawTriangle(Frame *frame, const Triangle *triangle, UINT32 color) {
    BoundingBox box = getBoundingBox(triangle, frame->camera.pos);

    for (INT32 y = box.min.y; y <= box.max.y; y++) {
        for (INT32 x = box.min.x; x <= box.max.x; x++) {
            
            Point p = { x, y };
            if (inTriangle(triangle, p, frame->camera.pos)) {
                drawPixel(frame, p, color / triangle->p[0].z); // Simple depth shading based on the z-coordinate of the first vertex
            }
        }
    }
}

#endif // RENDERER_H