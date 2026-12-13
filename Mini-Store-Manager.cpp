#include <windows.h>
#include <iostream>
#include <string>
#include <vector>
#include <cstdlib>

using namespace std;

// ==================== 1. OOP CLASSES ====================
class product {
protected:
    int productid;
    string productname;
    double productprice;
    int productquantity;

public:
    product(int id, string name, double price, int quantity) {
        productid = id;
        productname = name;
        productprice = price;
        productquantity = quantity;
    }

    virtual ~product() {}

    int getproductid() {
        return productid;
    }

    string getproductname() {
        return productname;
    }

    int getproductquantity() {
        return productquantity;
    }

    void setproductquantity(int quantity) {
        if (quantity >= 0) {
            productquantity = quantity;
        } else {
            cout << "Quantity cannot be negative" << endl;
        }
    }

    void setproductprice(double price) {
        if (price >= 0) {
            productprice = price;
        } else {
            cout << "Price cannot be negative" << endl;
        }
    }

    virtual double getfinalprice() {
        return productprice;
    }

    virtual void displayproductdetails() {
        cout << "Product ID: " << productid << endl;
        cout << "Product Name: " << productname << endl;
        cout << "Product Price: " << productprice << endl;
        cout << "Product Quantity: " << productquantity << endl;
    }
};

class regularproduct : public product {
public:
    regularproduct(int id, string name, double price, int quantity)
        : product(id, name, price, quantity) {}

    void displayproductdetails() override {
        cout << "Product ID: " << productid << endl;
        cout << "Product Name: " << productname << endl;
        cout << "Product Price: " << productprice << endl;
        cout << "Product Quantity: " << productquantity << endl;
    }
};

class discountedproduct : public product {
private:
    double discount;

public:
    discountedproduct(int id, string name, double price, int quantity, double discount)
        : product(id, name, price, quantity) {
        this->discount = discount;
    }

    double getfinalprice() override {
        return productprice - (productprice * discount / 100.0);
    }

    void displayproductdetails() override {
        cout << "Product ID: " << productid << endl;
        cout << "Product Name: " << productname << endl;
        cout << "Product Price: " << productprice << endl;
        cout << "Discount: " << discount << "%" << endl;
        cout << "Final Price: " << getfinalprice() << endl;
        cout << "Product Quantity: " << productquantity << endl;
    }
};

// ==================== 2. QUEUE (LINKED LIST) ====================
class Queue {
private:
    struct node {
        int orderId;
        string orderName;
        int quantity;
        int price;
        node* next;
    };
    node* front;
    node* rear;

public:
    Queue() {
        front = NULL;
        rear = NULL;
    }

    bool isEmpty() {
        return (front == NULL && rear == NULL);
    }

    void enqueue(int value, string name, int quantity, int price) {
        node* newnode = new node;
        newnode->orderId = value;
        newnode->orderName = name;
        newnode->quantity = quantity;
        newnode->price = price;
        newnode->next = NULL;

        if (isEmpty()) {
            front = rear = newnode;
        } else {
            rear->next = newnode;
            rear = newnode;
        }
    }

    void dequeue() {
        if (isEmpty()) {
            cout << "Queue is empty" << endl;
        } else {
            node* temp = front;
            front = front->next;
            if (front == NULL) {
                rear = NULL;
            }
            delete temp;
        }
    }

    void display() {
        if (isEmpty()) {
            cout << "Queue is empty" << endl;
        } else {
            node* vib = front;
            while (vib != NULL) {
                cout << "Order ID: " << vib->orderId << endl;
                cout << "Order Name: " << vib->orderName << endl;
                cout << "Quantity: " << vib->quantity << endl;
                cout << "Price: " << vib->price << endl;
                vib = vib->next;
            }
        }
    }
};

// ==================== 3. STACK (LINKED LIST) ====================
class Stack {
private:
    struct node {
        string type;
        int productID;
        double oldvalue;
        node* next;
    };
    node* top;

public:
    Stack() {
        top = NULL;
    }

    bool isEmpty() {
        return top == NULL;
    }

    void push(int value, string type, double oldvalue) {
        node* newnode = new node;
        newnode->productID = value;
        newnode->type = type;
        newnode->oldvalue = oldvalue;
        newnode->next = top;
        top = newnode;
    }

    void pop() {
        if (isEmpty()) {
            cout << "stack is empty" << endl;
        } else {
            node* temp = top;
            top = top->next;
            delete temp;
        }
    }

    void display() {
        if (isEmpty()) {
            cout << "stack is empty" << endl;
        } else {
            node* dis = top;
            while (dis != NULL) {
                cout << "Product ID: " << dis->productID;
                cout << " Type: " << dis->type;
                cout << " Old Value: " << dis->oldvalue << endl;
                dis = dis->next;
            }
            cout << endl;
        }
    }
};

// ==================== 4. STORE SYSTEM ====================
class StoreSystem {
private:
    vector<product*> products;
    Queue orderQueue;
    Stack undoStack;

public:
    void addProduct(product* p) {
        products.push_back(p);
    }

    string getProductsSummary() {
        if (products.empty()) {
            return "No products in store.\r\n";
        }
        string out = "=== Products ===\r\n";
        for (int i = 0; i < (int)products.size(); i++) {
            out += "ID: " + to_string(products[i]->getproductid()) +
                   " | Name: " + products[i]->getproductname() +
                   " | Final Price: " + to_string((int)products[i]->getfinalprice()) +
                   " | Qty: " + to_string(products[i]->getproductquantity()) + "\r\n";
        }
        return out;
    }

    bool addOrder(int orderId, string orderName, int quantity, int price) {
        orderQueue.enqueue(orderId, orderName, quantity, price);
        undoStack.push(orderId, "ADD_ORDER", (double)price);
        return true;
    }

    bool processNextOrder() {
        if (orderQueue.isEmpty()) {
            return false;
        }
        orderQueue.dequeue();
        return true;
    }

    bool undoLastAction() {
        if (undoStack.isEmpty()) {
            return false;
        }
        undoStack.pop();
        return true;
    }
};

// ==================== 5. WIN32 GUI ====================
StoreSystem store;

HWND hProdId, hProdName, hProdPrice, hProdQty, hProdDisc;
HWND hOrderId, hOrderName, hOrderQty, hOrderPrice;
HWND hOutput;

void AppendOutput(const string& text) {
    int len = GetWindowTextLengthA(hOutput);
    SendMessageA(hOutput, EM_SETSEL, len, len);
    string line = text + "\r\n";
    SendMessageA(hOutput, EM_REPLACESEL, FALSE, (LPARAM)line.c_str());
}

string ReadBox(HWND hWnd) {
    int len = GetWindowTextLengthA(hWnd);
    string str(len + 1, '\0');
    GetWindowTextA(hWnd, &str[0], len + 1);
    str.resize(len);
    return str;
}

LRESULT CALLBACK WndProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam) {
    switch (msg) {
    case WM_CREATE: {
        // قسم المنتجات
        CreateWindowA("STATIC", "Prod ID:", WS_VISIBLE | WS_CHILD, 20, 20, 65, 22, hwnd, NULL, NULL, NULL);
        hProdId = CreateWindowA("EDIT", "1", WS_VISIBLE | WS_CHILD | WS_BORDER | ES_NUMBER, 90, 20, 55, 24, hwnd, NULL, NULL, NULL);

        CreateWindowA("STATIC", "Name:", WS_VISIBLE | WS_CHILD, 155, 20, 45, 22, hwnd, NULL, NULL, NULL);
        hProdName = CreateWindowA("EDIT", "Laptop", WS_VISIBLE | WS_CHILD | WS_BORDER, 205, 20, 120, 24, hwnd, NULL, NULL, NULL);

        CreateWindowA("STATIC", "Price:", WS_VISIBLE | WS_CHILD, 335, 20, 45, 22, hwnd, NULL, NULL, NULL);
        hProdPrice = CreateWindowA("EDIT", "500", WS_VISIBLE | WS_CHILD | WS_BORDER, 385, 20, 65, 24, hwnd, NULL, NULL, NULL);

        CreateWindowA("STATIC", "Qty:", WS_VISIBLE | WS_CHILD, 460, 20, 35, 22, hwnd, NULL, NULL, NULL);
        hProdQty = CreateWindowA("EDIT", "10", WS_VISIBLE | WS_CHILD | WS_BORDER | ES_NUMBER, 500, 20, 50, 24, hwnd, NULL, NULL, NULL);

        CreateWindowA("STATIC", "Disc%:", WS_VISIBLE | WS_CHILD, 560, 20, 45, 22, hwnd, NULL, NULL, NULL);
        hProdDisc = CreateWindowA("EDIT", "0", WS_VISIBLE | WS_CHILD | WS_BORDER, 610, 20, 45, 24, hwnd, NULL, NULL, NULL);

        CreateWindowA("BUTTON", "Add Product", WS_VISIBLE | WS_CHILD | BS_PUSHBUTTON, 670, 18, 115, 28, hwnd, (HMENU)1, NULL, NULL);

        // قسم الطلبات
        CreateWindowA("STATIC", "Order ID:", WS_VISIBLE | WS_CHILD, 20, 65, 65, 22, hwnd, NULL, NULL, NULL);
        hOrderId = CreateWindowA("EDIT", "101", WS_VISIBLE | WS_CHILD | WS_BORDER | ES_NUMBER, 90, 65, 55, 24, hwnd, NULL, NULL, NULL);

        CreateWindowA("STATIC", "Item:", WS_VISIBLE | WS_CHILD, 155, 65, 45, 22, hwnd, NULL, NULL, NULL);
        hOrderName = CreateWindowA("EDIT", "Burger", WS_VISIBLE | WS_CHILD | WS_BORDER, 205, 65, 120, 24, hwnd, NULL, NULL, NULL);

        CreateWindowA("STATIC", "Qty:", WS_VISIBLE | WS_CHILD, 335, 65, 45, 22, hwnd, NULL, NULL, NULL);
        hOrderQty = CreateWindowA("EDIT", "2", WS_VISIBLE | WS_CHILD | WS_BORDER | ES_NUMBER, 385, 65, 65, 24, hwnd, NULL, NULL, NULL);

        CreateWindowA("STATIC", "Price:", WS_VISIBLE | WS_CHILD, 460, 65, 45, 22, hwnd, NULL, NULL, NULL);
        hOrderPrice = CreateWindowA("EDIT", "25", WS_VISIBLE | WS_CHILD | WS_BORDER | ES_NUMBER, 510, 65, 65, 24, hwnd, NULL, NULL, NULL);

        CreateWindowA("BUTTON", "Add Order", WS_VISIBLE | WS_CHILD | BS_PUSHBUTTON, 590, 63, 100, 28, hwnd, (HMENU)2, NULL, NULL);
        CreateWindowA("BUTTON", "Process Order", WS_VISIBLE | WS_CHILD | BS_PUSHBUTTON, 700, 63, 110, 28, hwnd, (HMENU)3, NULL, NULL);

        // أزرار العرض والتراجع
        CreateWindowA("BUTTON", "Show Products", WS_VISIBLE | WS_CHILD | BS_PUSHBUTTON, 20, 110, 130, 30, hwnd, (HMENU)4, NULL, NULL);
        CreateWindowA("BUTTON", "Undo Last", WS_VISIBLE | WS_CHILD | BS_PUSHBUTTON, 165, 110, 120, 30, hwnd, (HMENU)5, NULL, NULL);
        CreateWindowA("BUTTON", "Clear Log", WS_VISIBLE | WS_CHILD | BS_PUSHBUTTON, 300, 110, 100, 30, hwnd, (HMENU)6, NULL, NULL);

        // صندوق النتائج
        hOutput = CreateWindowA("EDIT", "",
                                WS_VISIBLE | WS_CHILD | WS_BORDER | WS_VSCROLL | ES_MULTILINE | ES_AUTOVSCROLL | ES_READONLY,
                                20, 155, 790, 290, hwnd, NULL, NULL, NULL);

        AppendOutput("Store System GUI initialized.");
        break;
    }

    case WM_COMMAND: {
        int id = LOWORD(wParam);
        if (id == 1) {
            int pid = atoi(ReadBox(hProdId).c_str());
            string pname = ReadBox(hProdName);
            double pprice = atof(ReadBox(hProdPrice).c_str());
            int pqty = atoi(ReadBox(hProdQty).c_str());
            double disc = atof(ReadBox(hProdDisc).c_str());

            if (pname.empty() || pprice < 0 || pqty < 0) {
                AppendOutput("[Error] Invalid product input.");
                break;
            }

            product* p = nullptr;
            if (disc > 0) {
                p = new discountedproduct(pid, pname, pprice, pqty, disc);
            } else {
                p = new regularproduct(pid, pname, pprice, pqty);
            }
            store.addProduct(p);
            AppendOutput("[Product Added] ID: " + to_string(pid) + ", Name: " + pname +
                         ", Final Price: " + to_string((int)p->getfinalprice()));
        }
        else if (id == 2) {
            int oid = atoi(ReadBox(hOrderId).c_str());
            string oname = ReadBox(hOrderName);
            int oqty = atoi(ReadBox(hOrderQty).c_str());
            int oprice = atoi(ReadBox(hOrderPrice).c_str());

            if (oname.empty() || oqty <= 0 || oprice < 0) {
                AppendOutput("[Error] Invalid order input.");
                break;
            }

            store.addOrder(oid, oname, oqty, oprice);
            AppendOutput("[Order Added -> Queue & Undo Stack] ID: " + to_string(oid) + ", Item: " + oname);
        }
        else if (id == 3) {
            if (store.processNextOrder()) {
                AppendOutput("[Processed] Oldest order dequeued from Queue.");
            } else {
                AppendOutput("[Queue Empty] No orders to process.");
            }
        }
        else if (id == 4) {
            AppendOutput(store.getProductsSummary());
        }
        else if (id == 5) {
            if (store.undoLastAction()) {
                AppendOutput("[Undo] Popped last action from Undo Stack.");
            } else {
                AppendOutput("[Stack Empty] Nothing to undo.");
            }
        }
        else if (id == 6) {
            SetWindowTextA(hOutput, "");
        }
        break;
    }

    case WM_DESTROY:
        PostQuitMessage(0);
        break;
    }
    return DefWindowProcA(hwnd, msg, wParam, lParam);
}

int WINAPI WinMain(HINSTANCE hInst, HINSTANCE, LPSTR, int nCmdShow) {
    WNDCLASSA wc = {};
    wc.lpfnWndProc = WndProc;
    wc.hInstance = hInst;
    wc.lpszClassName = "StoreProjectGUI";
    wc.hbrBackground = (HBRUSH)(COLOR_WINDOW + 1);

    RegisterClassA(&wc);

    HWND hwnd = CreateWindowA("StoreProjectGUI", "Store Management System (OOP + Queue + Stack)",
                              WS_OVERLAPPEDWINDOW | WS_VISIBLE,
                              CW_USEDEFAULT, CW_USEDEFAULT, 845, 500,
                              NULL, NULL, hInst, NULL);

    MSG msg;
    while (GetMessageA(&msg, NULL, 0, 0)) {
        TranslateMessage(&msg);
        DispatchMessageA(&msg);
    }
    return 0;
}