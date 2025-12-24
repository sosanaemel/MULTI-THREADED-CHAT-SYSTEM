#pragma once

// ⚠️ الترتيب مهم
#include <winsock2.h>
#include <ws2tcpip.h>
#include <windows.h>

#include <string>
#include <cstring>

#pragma comment(lib, "ws2_32.lib")

// Helper for strdup compatibility
inline char* dupString(const char* str) {
    size_t len = strlen(str) + 1;
    char* copy = (char*)malloc(len);
    if (copy) {
        memcpy(copy, str, len);
    }
    return copy;
}

// رسالة مخصصة للتواصل مع GUI
#define WM_SOCKET_MSG (WM_USER + 1)

// سوكت الاتصال الفعّال
extern SOCKET activeSocket;
extern HWND chatList;

// ================= System Message =================
void postSystemMessage(HWND hwnd, const std::string& msg)
{
    std::string fullMsg = "[System] " + msg;
    PostMessage(hwnd, WM_SOCKET_MSG, 0, (LPARAM)dupString(fullMsg.c_str()));
}

// ================= Receive Thread =================
DWORD WINAPI receiveThreadProc(LPVOID lpParam)
{
    HWND hwnd = (HWND)lpParam;
    char buffer[512];

    while (true)
    {
        int bytes = recv(activeSocket, buffer, sizeof(buffer) - 1, 0);

        if (bytes <= 0)
        {
            postSystemMessage(hwnd, "Connection closed");
            closesocket(activeSocket);
            break;
        }

        buffer[bytes] = '\0';

        std::string msg = "[clinet] ";
        msg += buffer;

        PostMessage(hwnd, WM_SOCKET_MSG, 0, (LPARAM)dupString(msg.c_str()));
    }
    return 0;
}

// ================= Run Server =================
void runServer(HWND hwnd, const std::string& ip, int port)
{
    WSADATA wsa;
    if (WSAStartup(MAKEWORD(2, 2), &wsa) != 0)
    {
        postSystemMessage(hwnd, "WSA Init failed");
        return;
    }

    SOCKET serverSocket = socket(AF_INET, SOCK_STREAM, 0);
    if (serverSocket == INVALID_SOCKET)
    {
        postSystemMessage(hwnd, "Socket creation failed");
        WSACleanup();
        return;
    }

    // السماح بإعادة استخدام العنوان
    int opt = 1;
    setsockopt(serverSocket, SOL_SOCKET, SO_REUSEADDR, (char*)&opt, sizeof(opt));

    sockaddr_in serverAddr{};
    serverAddr.sin_family = AF_INET;
    serverAddr.sin_port = htons(port);
    serverAddr.sin_addr.s_addr = INADDR_ANY;

    if (bind(serverSocket, (sockaddr*)&serverAddr, sizeof(serverAddr)) == SOCKET_ERROR)
    {
        postSystemMessage(hwnd, "Bind failed");
        closesocket(serverSocket);
        WSACleanup();
        return;
    }

    if (listen(serverSocket, 1) == SOCKET_ERROR)
    {
        postSystemMessage(hwnd, "Listen failed");
        closesocket(serverSocket);
        WSACleanup();
        return;
    }

    postSystemMessage(hwnd, "Server started on port " + std::to_string(port) + ", waiting...");

    sockaddr_in clientAddr{};
    int clientLen = sizeof(clientAddr);
    
    postSystemMessage(hwnd, "Waiting for accept()...");
    
    activeSocket = accept(serverSocket, (sockaddr*)&clientAddr, &clientLen);

    postSystemMessage(hwnd, "Accept returned!");

    if (activeSocket == INVALID_SOCKET)
    {
        int error = WSAGetLastError();
        postSystemMessage(hwnd, "Accept failed! Error: " + std::to_string(error));
        closesocket(serverSocket);
        WSACleanup();
        return;
    }

    closesocket(serverSocket);

    char* clientIP = inet_ntoa(clientAddr.sin_addr);
    postSystemMessage(hwnd, "Client connected from " + std::string(clientIP));
    
    postSystemMessage(hwnd, "Starting receive thread...");

    HANDLE hThread = CreateThread(NULL, 0, receiveThreadProc, (LPVOID)hwnd, 0, NULL);
    if (hThread == NULL)
    {
        postSystemMessage(hwnd, "Failed to create thread!");
    }
    else
    {
        postSystemMessage(hwnd, "Receive thread started successfully!");
    }
}

// ================= Run Client =================
void runClient(HWND hwnd, const std::string& ip, int port)
{
    WSADATA wsa;
    if (WSAStartup(MAKEWORD(2, 2), &wsa) != 0)
    {
        postSystemMessage(hwnd, "WSA Init failed");
        return;
    }

    activeSocket = socket(AF_INET, SOCK_STREAM, 0);
    if (activeSocket == INVALID_SOCKET)
    {
        postSystemMessage(hwnd, "Socket creation failed");
        WSACleanup();
        return;
    }

    sockaddr_in serverAddr{};
    serverAddr.sin_family = AF_INET;
    serverAddr.sin_port = htons(port);
    serverAddr.sin_addr.s_addr = inet_addr(ip.c_str());

    postSystemMessage(hwnd, "Connecting to " + ip + ":" + std::to_string(port) + "...");

    if (connect(activeSocket, (sockaddr*)&serverAddr, sizeof(serverAddr)) == SOCKET_ERROR)
    {
        int error = WSAGetLastError();
        postSystemMessage(hwnd, "Failed to connect! Error: " + std::to_string(error));
        closesocket(activeSocket);
        activeSocket = INVALID_SOCKET;
        WSACleanup();
        return;
    }

    postSystemMessage(hwnd, "Connected to server successfully!");

    CreateThread(NULL, 0, receiveThreadProc, (LPVOID)hwnd, 0, NULL);
}

// ================= Send Message =================
void sendMessage(const std::string& msg)
{
    if (activeSocket != INVALID_SOCKET)
    {
        send(activeSocket, msg.c_str(), msg.length(), 0);
    }
}

// ================= Thread Wrappers =================
struct ServerParams {
    HWND hwnd;
    std::string ip;
    int port;
};

DWORD WINAPI runServerThread(LPVOID lpParam) {
    ServerParams* params = (ServerParams*)lpParam;
    runServer(params->hwnd, params->ip, params->port);
    delete params;
    return 0;
}

DWORD WINAPI runClientThread(LPVOID lpParam) {
    ServerParams* params = (ServerParams*)lpParam;
    runClient(params->hwnd, params->ip, params->port);
    delete params;
    return 0;
}
