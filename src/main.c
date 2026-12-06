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
        .camera = { .pos = { .x = 0, .y = 0, .z = 0 } }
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
