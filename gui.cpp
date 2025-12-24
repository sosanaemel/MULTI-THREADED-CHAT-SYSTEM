#include <winsock2.h>
#include <windows.h>
#include <string>

#include "socket_helper.h"

#define ID_IP       1
#define ID_PORT     2
#define ID_SERVER   3
#define ID_CLIENT   4
#define ID_CHAT     5
#define ID_MSG      6
#define ID_SEND     7

SOCKET activeSocket = INVALID_SOCKET;
HWND chatList = NULL;


HINSTANCE hInst;
bool connected = false;

LRESULT CALLBACK WndProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam)
{
    static HWND hIp, hPort, hMsg;

    switch (msg)
    {
    case WM_CREATE:
        CreateWindow("STATIC", "IP", WS_CHILD | WS_VISIBLE, 10, 10, 40, 20, hwnd, NULL, hInst, NULL);
        hIp = CreateWindow("EDIT", "192.168.1.2", WS_CHILD | WS_VISIBLE | WS_BORDER, 50, 10, 140, 22, hwnd, (HMENU)ID_IP, hInst, NULL);

        CreateWindow("STATIC", "Port", WS_CHILD | WS_VISIBLE, 200, 10, 40, 20, hwnd, NULL, hInst, NULL);
        hPort = CreateWindow("EDIT", "9090", WS_CHILD | WS_VISIBLE | WS_BORDER, 240, 10, 80, 22, hwnd, (HMENU)ID_PORT, hInst, NULL);

        CreateWindow("BUTTON", "Server", WS_CHILD | WS_VISIBLE, 10, 40, 150, 30, hwnd, (HMENU)ID_SERVER, hInst, NULL);
        CreateWindow("BUTTON", "Client", WS_CHILD | WS_VISIBLE, 170, 40, 150, 30, hwnd, (HMENU)ID_CLIENT, hInst, NULL);

        chatList = CreateWindow("LISTBOX", "", WS_CHILD | WS_VISIBLE | WS_BORDER | WS_VSCROLL,
            10, 80, 310, 150, hwnd, (HMENU)ID_CHAT, hInst, NULL);

        hMsg = CreateWindow("EDIT", "", WS_CHILD | WS_VISIBLE | WS_BORDER,
            10, 240, 230, 25, hwnd, (HMENU)ID_MSG, hInst, NULL);

        CreateWindow("BUTTON", "Send", WS_CHILD | WS_VISIBLE,
            250, 240, 70, 25, hwnd, (HMENU)ID_SEND, hInst, NULL);
        break;

    case WM_COMMAND:
        if (LOWORD(wParam) == ID_SERVER && !connected)
        {
            char ip[32], port[10];
            GetWindowText(hIp, ip, 32);
            GetWindowText(hPort, port, 10);

            connected = true;
            ServerParams* sp = new ServerParams{hwnd, ip, atoi(port)};
            CreateThread(NULL, 0, runServerThread, sp, 0, NULL);
        }

        if (LOWORD(wParam) == ID_CLIENT && !connected)
        {
            char ip[32], port[10];
            GetWindowText(hIp, ip, 32);
            GetWindowText(hPort, port, 10);

            connected = true;
            ServerParams* cp = new ServerParams{hwnd, ip, atoi(port)};
            CreateThread(NULL, 0, runClientThread, cp, 0, NULL);
        }

        if (LOWORD(wParam) == ID_SEND && connected)
        {
            char msg[256];
            GetWindowText(hMsg, msg, 256);

            if (strlen(msg) > 0 && activeSocket != INVALID_SOCKET)
            {
                sendMessage(msg);
                std::string fullMsg = "Me: " + std::string(msg);
                SendMessage(chatList, LB_ADDSTRING, 0, (LPARAM)dupString(fullMsg.c_str()));
                SetWindowText(hMsg, "");
            }
        }
        break;

    case WM_SOCKET_MSG:
        SendMessage(chatList, LB_ADDSTRING, 0, lParam);
        if (strstr((char*)lParam, "closed") || strstr((char*)lParam, "Failed"))
        {
            connected = false;
        }
        free((void*)lParam);
        break;

    case WM_DESTROY:
        PostQuitMessage(0);
        break;
    }
    return DefWindowProc(hwnd, msg, wParam, lParam);
}

int WINAPI WinMain(HINSTANCE hInstance, HINSTANCE, LPSTR, int)
{
    hInst = hInstance;

    WNDCLASS wc{};
    wc.lpfnWndProc = WndProc;
    wc.hInstance = hInstance;
    wc.lpszClassName = "ChatApp";

    RegisterClass(&wc);

    HWND hwnd = CreateWindow("ChatApp", "Socket Chat",
        WS_OVERLAPPEDWINDOW, 100, 100, 350, 330,
        NULL, NULL, hInstance, NULL);

    ShowWindow(hwnd, SW_SHOW);

    MSG msg;
    while (GetMessage(&msg, NULL, 0, 0))
    {
        TranslateMessage(&msg);
        DispatchMessage(&msg);
    }
    return 0;
}
