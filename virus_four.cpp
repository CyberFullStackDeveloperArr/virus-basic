#include <iostream>
#include <windows.h>

void typeText(const std::string& text) {
    for (char c : text) {
        SHORT key = VkKeyScan(c);  
        keybd_event((BYTE)key, 0, 0, 0);     
        keybd_event((BYTE)key, 0, KEYEVENTF_KEYUP, 0);  
        Sleep(100);  
    }
}

void lockMouseAndKeyboard(int durationSeconds) {
    POINT fixedPoint = { 0, 0 };  

    DWORD startTime = GetTickCount();
    DWORD endTime = startTime + (durationSeconds * 1000);

    while (GetTickCount() < endTime) {
        SetCursorPos(fixedPoint.x, fixedPoint.y);

        for (int i = 0; i < 256; i++) {
            keybd_event(i, 0, KEYEVENTF_KEYUP, 0);
        }

        Sleep(10); 
    }
}

int main() {
    system("start notepad");
    Sleep(2000);  

    std::string message = "SAYA ADALAH VIRUS...!";
    typeText(message);

    std::cout << "Mengunci keyboard dan mouse selama 5 menit...\n";
    lockMouseAndKeyboard(300); 

    std::cout << "Input keyboard dan mouse telah dikembalikan.\n";
    return 0;
}