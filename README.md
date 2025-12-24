# Chat Application (C++ | WinAPI | Sockets | Shared Memory)

## 📌 Project Description
This project is a **Chat Application developed in C++ using WinAPI on Windows**.  
It demonstrates **two different communication mechanisms**:

1. **Socket Programming (Client / Server over Network)**
2. **Shared Memory (Inter-Process Communication on the same machine)**

The project focuses on **Operating Systems and Networking concepts**, including:
- Multithreading
- Synchronization
- Client-Server Architecture
- Windows API programming

---

## 🎯 Project Objectives
- Understand TCP/IP socket communication
- Implement Client / Server architecture
- Use multithreading to avoid blocking the GUI
- Apply IPC concepts using Shared Memory
- Prevent race conditions using Semaphore
- Safely update GUI from background threads

---

## 🧠 Concepts Used
- C++ (Standard Library)
- WinAPI (Windows GUI & Threads)
- Winsock (TCP Sockets)
- Multithreading
- PostMessage & Custom Windows Messages
- Shared Memory
- Semaphore Synchronization
- Race Condition Handling

---

## 🗂️ Project Structure

├── main.cpp
│ └── Console entry point (choose Server or Client)
│
├── socket_helper.h
│ └── Socket logic:
│ - Server / Client
│ - send / recv
│ - Threads
│ - Communication with GUI
│
├── gui.cpp
│ └── GUI for socket-based chat (WinAPI)
│
├── shared_gui.cpp
│ └── GUI for shared memory chat (IPC)
│

---

## 🏗️ System Architecture

markdown
Copy code
            CHAT APPLICATION
    ┌────────────────────────────┐
    │        Communication        │
    └────────────┬───────────────┘
                 │
  ┌──────────────┴───────────────┐
  │                              │
Socket Programming Shared Memory
(Client / Server) (IPC - WinAPI)

markdown
Copy code

---

## 🔌 Socket Chat Explanation

### How It Works
- One program runs as **Server**
- Another program runs as **Client**
- Communication is done using **TCP sockets**
- Receiving messages is handled in a **separate thread**
- GUI updates are done using `PostMessage` to avoid thread issues

### Server Flow
WSAStartup
socket
bind
listen
accept
recv / send
closesocket

shell
Copy code

### Client Flow
WSAStartup
socket
connect
recv / send
closesocket

yaml
Copy code

---

## 🧵 Multithreading Design

### Why Threads Are Used
- Functions like `accept()` and `recv()` are **blocking**
- Running them in the GUI thread would freeze the interface
- Threads allow the GUI to remain responsive

### Thread Structure
GUI Thread → Handles UI
Socket Thread → Handles recv() and accept()

yaml
Copy code

---

## 📩 recv() Function Explanation
- `recv()` is used to **receive data from the socket**
- It is a **blocking function**
- Return values:
  - `> 0` → Data received
  - `= 0` → Connection closed
  - `< 0` → Error occurred

Because it is blocking, `recv()` runs in a **separate thread**.

---

## 🪟 GUI Communication (WinAPI)
- GUI components must be accessed **only from the GUI thread**
- Background threads send messages using:
```cpp
PostMessage(hwnd, WM_SOCKET_MSG, ...)
A custom message (WM_SOCKET_MSG) is used to safely update the UI

🔄 Shared Memory Chat Explanation
What Is Shared Memory?
A memory region shared between two processes

Used for fast communication on the same machine

How It Works
arduino
Copy code
Process A  ↔  Shared Memory  ↔  Process B
Shared Data Structure
Circular buffer storing last 10 messages

Index calculated using:

cpp
Copy code
index = count % 10
🔐 Synchronization Using Semaphore
Prevents multiple processes from accessing shared memory simultaneously

Avoids:

Race conditions

Data corruption

▶️ How to Compile and Run
🔹 Requirements
Windows OS

MinGW / g++

C++17 or later

Winsock library (ws2_32)

🔹 Compile Socket GUI
bash
Copy code
g++ gui.cpp -o socket_chat -lws2_32
Run:

bash
Copy code
socket_chat
🔹 Compile Shared Memory Chat
bash
Copy code
g++ shared_gui.cpp -o shared_chat
Run two instances:

bash
Copy code
shared_chat
🔹 Compile Console Version
bash
Copy code
g++ main.cpp -o chat_console -lws2_32
Run:

bash
Copy code
chat_console
Choose:

arduino
Copy code
1 → Run Server
2 → Run Client
