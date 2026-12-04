
#include <Uefi.h>
#include <Protocol/GraphicsOutput.h>
#include <Library/UefiBootServicesTableLib.h>

UINT32 time(UINT32 minutes, UINT32 seconds, UINT32 miliseconds, UINT32 microseconds) {
    return microseconds + (miliseconds * 1000) + (seconds * 1000000) + (minutes * 60000000);
}

enum Colors {
    Black = 0x000000,
    White = 0xFFFFFF,

    Red   = 0xFF0000,
    Green = 0x00FF00,
    Blue  = 0x0000FF,

    Cyan    = 0x00FFFF,
    Magenta = 0xFF00FF,
    Yellow  = 0xFFFF00
};

typedef struct {
    EFI_GRAPHICS_OUTPUT_PROTOCOL *Gop;

    UINT32 *Buffer; // For now just literal (UINT32*)(UINTN)Gop->Mode->FrameBufferBase;
    UINT32 Width;
    UINT32 Height;
} Frame; // Right now it's redundant to Gop, but in the future it will be used to store more information about the frame.



void drawPixel(Frame *frame, UINT32 x, UINT32 y, UINT32 color) {
    if (x >= frame->Width || y >= frame->Height) return;
    frame->Buffer[y * frame->Width + x] = color;
}

// I imagine Gop->Blt to draw a horizontal line more efficiently than a vertical one but I need to do more research on this
void drawStride(Frame *frame, UINT32 x, UINT32 y, UINT32 width, UINT32 height, UINT32 color) {
    EFI_GRAPHICS_OUTPUT_BLT_PIXEL* pixel = (EFI_GRAPHICS_OUTPUT_BLT_PIXEL*)&color;
    frame->Gop->Blt(frame->Gop, pixel, EfiBltVideoFill, 0, 0, x, y, width, height, 0);
}

void drawRect(Frame *frame, UINT32 x, UINT32 y, UINT32 width, UINT32 height, UINT32 color) {
    for (UINT32 i = y; i < y + height; i++) {
        drawStride(frame, x, i, width, 1, color);
    }
}

void clearScreen(Frame *frame, UINT32 color) {
    EFI_GRAPHICS_OUTPUT_BLT_PIXEL* pixel = (EFI_GRAPHICS_OUTPUT_BLT_PIXEL*)&color;
    frame->Gop->Blt(frame->Gop, pixel, EfiBltVideoFill, 0, 0, 0, 0, frame->Width, frame->Height, 0);
}


typedef struct {
    UINT32 x;
    UINT32 y;
} Point;

typedef struct {
    UINT32 x;
    UINT32 y;
    UINT32 z;
} Point3D;

Point projectPoint(Point3D *point) {
    if (point->z == 0) return (Point){ .x = 0, .y = 0 };
    Point p = {
        .x = point->x / point->z,
        .y = point->y / point->z
    };
    return p;
}

typedef struct {
    Point3D p[3];
} Triangle;

typedef struct {
    Point min;
    Point max;
} BoundingBox;

BoundingBox getBoundingBox(Triangle *triangle) {
    Point p[3]; // ToDo: this logic should be separated later
    for (int i = 0; i < 3; i++) 
        p[i] = projectPoint(&triangle->p[i]);
    

    BoundingBox box = {
        .min = { .x = p[0].x, .y = p[0].y },
        .max = { .x = p[0].x, .y = p[0].y }
    };

    for (int i = 1; i < 3; i++) {
        if (p[i].x < box.min.x) box.min.x = p[i].x;
        else if (p[i].x > box.max.x) box.max.x = p[i].x;

        if (p[i].y < box.min.y) box.min.y = p[i].y;
        else if (p[i].y > box.max.y) box.max.y = p[i].y;
    }

    return box;
}

BOOLEAN inTriangle(Triangle *triangle, Point *p) {
    BoundingBox box = getBoundingBox(triangle);

    if (p->x < box.min.x || p->x > box.max.x || p->y < box.min.y || p->y > box.max.y) return FALSE;

    for(UINT32 i = 0; i < 3; ++i) {
        Point p1 = projectPoint(&triangle->p[i]);
        Point p2 = projectPoint(&triangle->p[(i + 1) % 3]);

        INT32 crossProduct = (p2.x - p1.x) * (p->y - p1.y) - (p2.y - p1.y) * (p->x - p1.x);
        if (crossProduct < 0) return FALSE;
    }
    return TRUE;
}

void drawTriangle(Frame *frame, Triangle *triangle, UINT32 color) {
    BoundingBox box = getBoundingBox(triangle);

    for (UINT32 y = box.min.y; y <= box.max.y; y++) {
        for (UINT32 x = box.min.x; x <= box.max.x; x++) {
            Point p = { .x = x, .y = y };
            if (inTriangle(triangle, &p)) {
                drawPixel(frame, x, y, color / triangle->p[0].z); // Simple depth shading based on the z-coordinate of the first vertex
            }
        }
    }
}

typedef struct {
    Triangle triangles[16];
} Model;


EFI_STATUS EFIAPI UefiMain(EFI_HANDLE ImageHandle, EFI_SYSTEM_TABLE *SystemTable) {
    EFI_GRAPHICS_OUTPUT_PROTOCOL *Gop;

    EFI_STATUS Status = gBS->LocateProtocol(&gEfiGraphicsOutputProtocolGuid, NULL, (VOID **)&Gop);

    if (EFI_ERROR(Status)) return Status;
    
    Frame frame = {
        .Gop = Gop,
        .Buffer = (UINT32*)(UINTN)Gop->Mode->FrameBufferBase,
        .Width = Gop->Mode->Info->HorizontalResolution,
        .Height = Gop->Mode->Info->VerticalResolution
    };

    UINT32 ttl = 10000;
    Triangle triangle = {
        .p[0] = { .x = 100, .y = 100, .z = 1 },
        .p[1] = { .x = 200, .y = 100, .z = 1 },
        .p[2] = { .x = 150, .y = 200, .z = 1 }
    };
    while(ttl--) {
        clearScreen(&frame, Black);

        drawTriangle(&frame, &triangle, Red);
        gBS->Stall(time(0, 0, 250, 0)); 
        for (int i = 0; i < 3; i++) {
            triangle.p[i].x += 1;
            triangle.p[i].y += 1;
            //triangle.p[i].z += z;
        }
    }

    if (EFI_ERROR(Status))  return Status;
    
    
    return EFI_SUCCESS;
}
