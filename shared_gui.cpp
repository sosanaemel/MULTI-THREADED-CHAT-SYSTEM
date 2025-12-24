#include <windows.h>
#include <string>
#include <thread>
#include <stdio.h>

#define ID_SEND   1
#define ID_INPUT  2
#define ID_OUTPUT 3
#define ID_NAME   4

struct SharedData {
    char messages[10][256];
    int count;
};

HANDLE hMapFile;
SharedData* pSharedData;
HANDLE semaphore;

HWND hInput, hOutput, hName;

// إضافة رسالة في صندوق العرض
void appendMessage(const std::string& msg) {
    int len = GetWindowTextLength(hOutput);
    SendMessage(hOutput, EM_SETSEL, len, len);
    SendMessage(hOutput, EM_REPLACESEL, FALSE, (LPARAM)msg.c_str());
    SendMessage(hOutput, EM_REPLACESEL, FALSE, (LPARAM)"\r\n");
}

// مراقبة الـ Shared Memory
void monitorSharedMemory() {
    int lastCount = 0;
    while (true) {
        WaitForSingleObject(semaphore, INFINITE);

        while (pSharedData->count > lastCount) {
            appendMessage(pSharedData->messages[lastCount % 10]);
            lastCount++;
        }

        ReleaseSemaphore(semaphore, 1, NULL);
        Sleep(500);
    }
}

// إرسال رسالة
void sendMessage() {
    char msg[256];
    char name[100];

    GetWindowText(hInput, msg, 256);
    GetWindowText(hName, name, 100);

    if (strlen(msg) == 0 || strlen(name) == 0)
        return;

    WaitForSingleObject(semaphore, INFINITE);

    sprintf(
        pSharedData->messages[pSharedData->count % 10],
        "%s: %s",
        name,
        msg
    );

    pSharedData->count++;

    ReleaseSemaphore(semaphore, 1, NULL);

    SetWindowText(hInput, "");
}

// Window Procedure
LRESULT CALLBACK WindowProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam) {
    switch (msg) {
    case WM_COMMAND:
        if (LOWORD(wParam) == ID_SEND) {
            sendMessage();
        }
        break;

    case WM_DESTROY:
        PostQuitMessage(0);
        break;
    }
    return DefWindowProc(hwnd, msg, wParam, lParam);
}

int WINAPI WinMain(HINSTANCE hInstance, HINSTANCE, LPSTR, int nCmdShow) {

    // إنشاء Shared Memory
    hMapFile = CreateFileMapping(
        INVALID_HANDLE_VALUE,
        NULL,
        PAGE_READWRITE,
        0,
        sizeof(SharedData),
        TEXT("ChatSharedMemory")
    );

    pSharedData = (SharedData*)MapViewOfFile(
        hMapFile,
        FILE_MAP_ALL_ACCESS,
        0, 0,
        sizeof(SharedData)
    );

    // تهيئة أول مرة
    if (pSharedData->count == 0) {
        pSharedData->count = 0;
    }

    // إنشاء Semaphore
    semaphore = CreateSemaphore(NULL, 1, 1, TEXT("ChatSemaphore"));

    // تسجيل الكلاس
    const char CLASS_NAME[] = "SharedMemoryChat";
    WNDCLASS wc = {};
    wc.lpfnWndProc = WindowProc;
    wc.hInstance = hInstance;
    wc.lpszClassName = CLASS_NAME;

    RegisterClass(&wc);

    // إنشاء النافذة
    HWND hwnd = CreateWindowEx(
        0,
        CLASS_NAME,
        "Shared Memory Chat",
        WS_OVERLAPPEDWINDOW,
        CW_USEDEFAULT, CW_USEDEFAULT,
        500, 400,
        NULL, NULL,
        hInstance, NULL
    );

    // TextBox الاسم
    hName = CreateWindowEx(
        WS_EX_CLIENTEDGE,
        "EDIT",
        "",
        WS_CHILD | WS_VISIBLE | ES_AUTOHSCROLL,
        10, 10, 200, 25,
        hwnd, (HMENU)ID_NAME, hInstance, NULL
    );

    // TextBox عرض الرسائل
    hOutput = CreateWindowEx(
        WS_EX_CLIENTEDGE,
        "EDIT",
        "",
        WS_CHILD | WS_VISIBLE | WS_VSCROLL |
        ES_MULTILINE | ES_AUTOVSCROLL | ES_READONLY,
        10, 45, 460, 240,
        hwnd, (HMENU)ID_OUTPUT, hInstance, NULL
    );

    // TextBox إدخال الرسالة
    hInput = CreateWindowEx(
        WS_EX_CLIENTEDGE,
        "EDIT",
        "",
        WS_CHILD | WS_VISIBLE | ES_AUTOHSCROLL,
        10, 300, 360, 30,
        hwnd, (HMENU)ID_INPUT, hInstance, NULL
    );

    // زر Send
    CreateWindow(
        "BUTTON",
        "Send",
        WS_CHILD | WS_VISIBLE,
        380, 300, 80, 30,
        hwnd, (HMENU)ID_SEND, hInstance, NULL
    );

    ShowWindow(hwnd, nCmdShow);

    // Thread مراقبة الـ Shared Memory
    std::thread(monitorSharedMemory).detach();

    // Message Loop
    MSG msg = {};
    while (GetMessage(&msg, NULL, 0, 0)) {
        TranslateMessage(&msg);
        DispatchMessage(&msg);
    }

    return 0;
}
