#include <Library/UefiBootServicesTableLib.h>

#include "renderer.h"

UINT32 time(UINT32 minutes, UINT32 seconds, UINT32 miliseconds, UINT32 microseconds) {
    return microseconds + (miliseconds * 1000) + (seconds * 1000000) + (minutes * 60000000);
}

EFI_STATUS EFIAPI UefiMain(EFI_HANDLE ImageHandle, EFI_SYSTEM_TABLE *SystemTable) {
    EFI_GRAPHICS_OUTPUT_PROTOCOL *Gop;

    EFI_STATUS Status = gBS->LocateProtocol(&gEfiGraphicsOutputProtocolGuid, NULL, (VOID **)&Gop);

    if (EFI_ERROR(Status)) return Status;
    
    Frame frame = {
        .Gop = Gop,
        .Buffer = (UINT32*)(UINTN)Gop->Mode->FrameBufferBase,
        .Width = Gop->Mode->Info->HorizontalResolution,
        .Height = Gop->Mode->Info->VerticalResolution,
        .camera = { .pos = { .x = frame.Width / 2, .y = frame.Height / 2, .z = 0 } }
    };

    Point3D center = { .x = frame.Width / 2, .y = frame.Height, .z = 0 };

    Triangle triangle = {
        .p[0] = { .x = center.x - 50, .y = center.y - 50, .z = 2 },
        .p[1] = { .x = center.x + 50, .y = center.y - 50, .z = 2 },
        .p[2] = { .x = center.x,      .y = center.y + 50, .z = 2 }
    };

    UINT32 ttl = 10000;
    while(ttl--) {
        clearScreen(&frame, Black);

        drawTriangle(&frame, &triangle, Red);
        gBS->Stall(time(0, 0, 100, 0)); 
        for (int i = 0; i < 3; i++) {
            triangle.p[i].x += 5;
            //triangle.p[i].y += 5;
            //triangle.p[i].z += z;
        }
    }

    if (EFI_ERROR(Status))  return Status;
    
    return EFI_SUCCESS;
}
