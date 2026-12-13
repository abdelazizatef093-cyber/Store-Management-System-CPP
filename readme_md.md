# Store Management System (C++ | OOP + Data Structures + Win32 GUI)

A desktop **Store, Inventory, and Order Management System** built in C++. This project combines **Object-Oriented Programming (OOP)** principles, custom **Linked-List-based Data Structures (Queue & Stack)**, and a native **Windows Win32 Graphical User Interface (GUI)**.

---

## Key Features

- **Product Inventory Management (OOP):**
  - Base `product` class with encapsulation (getters, setters, input validation).
  - Inheritance and Runtime Polymorphism (`virtual` functions & `override`) with `regularproduct` and `discountedproduct` (automatic discount calculation).
- **Order Processing (Linked-List Queue - FIFO):**
  - Custom `Queue` implementation using singly linked nodes (`front` and `rear` pointers) to enqueue incoming customer orders and dequeue/process the oldest order first.
- **Action History & Undo (Linked-List Stack - LIFO):**
  - Custom `Stack` implementation using linked nodes (`top` pointer) to record order actions and revert the most recent operation.
- **Native Desktop GUI (Win32 API):**
  - Interactive Windows interface for adding regular/discounted products, viewing store inventory, queuing orders, processing orders, and triggering undo actions with a real-time activity log.

---

## Project Architecture

```text
Store-Management-System-CPP/
├── StoreGUI.cpp    # Complete source code (OOP classes, Queue, Stack, StoreSystem, Win32 GUI)
└── README.md       # Project documentation
```

### Core Components
1. **`product` / `regularproduct` / `discountedproduct`**: Manages product ID, name, base price, quantity, discount percentage, and final price calculation.
2. **`Queue`**: Custom FIFO linked-list queue handling customer order scheduling (`enqueue`, `dequeue`, `isEmpty`).
3. **`Stack`**: Custom LIFO linked-list stack tracking recent order actions for undo support (`push`, `pop`, `isEmpty`).
4. **`StoreSystem`**: Central manager class connecting the product catalog (`std::vector<product*>`), `orderQueue`, and `undoStack`.
5. **Win32 GUI (`WndProc` & `WinMain`)**: Handles window creation, input controls, button events, and live log output.

---

## How to Build and Run (Windows)

### Prerequisites
- Windows OS
- A C++ compiler supporting Win32 API (such as **MinGW / g++**)

### Compile & Execute
Open PowerShell or Command Prompt in the project directory and run:

```powershell
g++ StoreGUI.cpp -o StoreGUI.exe -lgdi32 -luser32 -mwindows
.\StoreGUI.exe
```

---

## Usage Guide

1. **Add a Product:** Enter `Prod ID`, `Name`, `Price`, `Qty`, and `Disc%` (`0` for regular product, `> 0` for discounted product), then click **Add Product**.
2. **View Products:** Click **Show Products** to display all registered products and their final prices in the log window.
3. **Add an Order:** Enter `Order ID`, `Item`, `Qty`, and `Price`, then click **Add Order** to push it into the order queue and undo stack.
4. **Process Next Order:** Click **Process Order** to serve and remove the oldest order from the queue (`FIFO`).
5. **Undo Last Action:** Click **Undo Last** to pop the most recent action from the stack (`LIFO`).