#include <stdio.h>
#include <windows.h>
#include <stdlib.h>

int main()
{
    char pcname[MAX_COMPUTERNAME_LENGTH + 1];
    DWORD pcnamesize = sizeof(pcname);

    GetComputerNameA(pcname, &pcnamesize);

    DWORD diskserial = 0;

    GetVolumeInformationA("C:\\", NULL, 0, &diskserial, NULL, NULL, NULL, 0);

    DWORD systemid = diskserial;
    for(int i = 0; pcname[i] != '\0'; i++)
    {
        systemid = (systemid ^ pcname[i]) + (i * 17);
    }

    printf("=== KEYGENME v1.0 ===\n");
    printf("Computer Name = %s\n", pcname);
    printf("System ID          = %08X\n\n", systemid);

    DWORD valid_serial = (systemid ^ 0x5A5A5A5A) + 0x1337;

    while (1)
    {
        char inputbuffer[32];
        printf("Please enter the Serial key: ");
        fgets(inputbuffer, sizeof(inputbuffer), stdin);
        if (inputbuffer[0] == '\n') {
            continue;
        }
        DWORD entered_serial = (DWORD)strtoul(inputbuffer, NULL, 16);

        char message[128];

        if(entered_serial == valid_serial)
        {
            wsprintfA(message, "Congrats %s! Activation Succesful", pcname);
            MessageBoxA(NULL, message, "License active", MB_OK | MB_ICONINFORMATION);
            break;
        }
        else
        {
            wsprintfA(message, "The code %08X you entered is invalid", entered_serial);
            MessageBoxA(NULL, message, "Error", MB_OK | MB_ICONERROR);
        }
    }

    return 0;
}
