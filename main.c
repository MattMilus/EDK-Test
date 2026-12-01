
#include <Uefi.h>
#include <Protocol/GraphicsOutput.h>
#include <Library/UefiBootServicesTableLib.h>

EFI_STATUS EFIAPI UefiMain(EFI_HANDLE ImageHandle, EFI_SYSTEM_TABLE *SystemTable) {
    EFI_STATUS Status;
    EFI_GRAPHICS_OUTPUT_PROTOCOL *Gop;

    Status = gBS->LocateProtocol(
        &gEfiGraphicsOutputProtocolGuid,
        NULL,
        (VOID **)&Gop
    );

    if (EFI_ERROR(Status)) {
        return Status;
    }

    UINT32 Width = 100;
    UINT32 Height = 100;

    EFI_GRAPHICS_OUTPUT_BLT_PIXEL Green = {
        .Blue = 0,
        .Green = 255,
        .Red = 0,
        .Reserved = 0
    };

    
    Status = Gop->Blt(
        Gop, 
        &Green,
        EfiBltVideoFill,
        0, 0, 
        0, 0,
        Width,
        Height,
        0
    );

    if (EFI_ERROR(Status)) {
        return Status;
    }

    gBS->Stall(5000000);
    
    

    return EFI_SUCCESS;
}
