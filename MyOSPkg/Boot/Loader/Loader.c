
#include <Uefi.h>

#include <Library/UefiLib.h>

EFI_STATUS
EFIAPI
UefiMain(
    IN EFI_HANDLE ImageHandle,
    IN EFI_SYSTEM_TABLE *SystemTable
)
{
    Print(L"\r\n");
    Print(L"================================\r\n");
    Print(L"       MyOS Bootloader v0.1     \r\n");
    Print(L"================================\r\n");

    Print(L"Hello from MyOS!\r\n");
    Print(L"UEFI environment initialized.\r\n");

    Print(L"\r\nPress any key to exit...\r\n");

    SystemTable->ConIn->Reset(SystemTable->ConIn, FALSE);

    UINTN Index;
    SystemTable->BootServices->WaitForEvent(
        1,
        &SystemTable->ConIn->WaitForKey,
        &Index
    );

    EFI_INPUT_KEY Key;
    SystemTable->ConIn->ReadKeyStroke(
        SystemTable->ConIn,
        &Key
    );

    return EFI_SUCCESS;
}
