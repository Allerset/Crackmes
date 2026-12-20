#include <stdio.h>
#include <windows.h>
#include <time.h>

int main()
{
    DWORD diskSerialNumber = 0;
    char userName[256];
    DWORD nameSize = sizeof(userName);

    GetUserNameA(userName, &nameSize);

    GetVolumeInformationA("C:\\", NULL, 0, &diskSerialNumber, NULL, NULL, NULL, 0);

    DWORD hwidKey = diskSerialNumber;
    for (int i = 0; userName[i] != '\0'; i++)
    {
        hwidKey = hwidKey ^ (userName[i] << (i % 24));
    }

    HKEY hKey;
    DWORD encryptedInstallTime = 0;
    DWORD dataSize = sizeof(DWORD);
    DWORD disposition = 0;

    RegCreateKeyExA(
        HKEY_CURRENT_USER,
        "Software\\MyTrialAppSA",
        0, NULL, REG_OPTION_NON_VOLATILE,
        KEY_ALL_ACCESS, NULL, &hKey, &disposition
    );

    DWORD currentTime = (DWORD)time(NULL);

    if (disposition == REG_CREATED_NEW_KEY)
    {
        DWORD expiredTime = currentTime - (31 * 24 * 60 * 60);
        encryptedInstallTime = expiredTime ^ hwidKey;
        RegSetValueExA(hKey, "Data", 0, REG_DWORD, (BYTE*)&encryptedInstallTime, sizeof(DWORD));
    }

    else
    {
        RegQueryValueExA(hKey, "Data", NULL, NULL, (BYTE*)&encryptedInstallTime, &dataSize);
    }

    DWORD actualInstallTime = encryptedInstallTime ^ hwidKey;
    DWORD elapsedSeconds = currentTime - actualInstallTime;
    DWORD thirtyDaysInSeconds = 30 * 24 * 60 * 60;

    if (elapsedSeconds >= thirtyDaysInSeconds)
    {
        MessageBoxA(NULL, "Your 30-day trial period has expired. Please renew!", "License Error", MB_OK | MB_ICONERROR);
        RegCloseKey(hKey);
        return 1;
    }
    else
    {
        DWORD remainingDays = (thirtyDaysInSeconds - elapsedSeconds) / (24 * 60 * 60);
        char message[128];
        wsprintfA(message, "License valid! Remaining trial period: %lu days.", remainingDays);
        MessageBoxA(NULL, message, "Welcome", MB_OK | MB_ICONINFORMATION);
    }

    RegCloseKey(hKey);

    return 0;
}
