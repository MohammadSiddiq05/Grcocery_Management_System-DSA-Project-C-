#include <iostream>
#include <string>
using namespace std;

// ITEM STRUCT 
struct Item {
    int id;
    string name;
    float price;
    int quantity;
    Item* next;
};

// STACK (Order History)
struct Order {
    int orderID;
    float total;
    Order* next;
};

Order* orderTop = NULL;

// QUEUE (Billing) 
struct BillItem {
    string name;
    float price;
    int qty;
    BillItem* next;
};

BillItem* front = NULL;
BillItem* rear = NULL;

// INVENTORY HEAD
Item* head = NULL;

// ADD ITEM 
void addItem() {
    Item* newItem = new Item();

    cout << "Enter Item ID: ";
    cin >> newItem->id;
    cin.ignore();

    cout << "Enter Item Name: ";
    getline(cin, newItem->name);

    cout << "Enter Price: ";
    cin >> newItem->price;

    cout << "Enter Quantity: ";
    cin >> newItem->quantity;

    newItem->next = head;
    head = newItem;

    cout << "Item Added Successfully!\n";
}

// DISPLAY ITEMS
void displayItems() {
    if (!head) {
        cout << "Inventory Empty!\n";
        return;
    }

    Item* temp = head;
    cout << "\nID\tName\tPrice\tQty\n";
    while (temp) {
        cout << temp->id << "\t" << temp->name << "\t"
             << temp->price << "\t" << temp->quantity << endl;
        temp = temp->next;
    }
}

// SEARCH ITEM (LINEAR)
Item* searchItem(int id) {
    Item* temp = head;
    while (temp) {
        if (temp->id == id)
            return temp;
        temp = temp->next;
    }
    return NULL;
}

// UPDATE ITEM
void updateItem() {
    int id;
    cout << "Enter Item ID to Update: ";
    cin >> id;

    Item* item = searchItem(id);
    if (!item) {
        cout << "Item Not Found!\n";
        return;
    }

    cout << "Enter New Price: ";
    cin >> item->price;

    cout << "Enter New Quantity: ";
    cin >> item->quantity;

    cout << "Item Updated!\n";
}

// DELETE ITEM 
void deleteItem() {
    int id;
    cout << "Enter Item ID to Delete: ";
    cin >> id;

    Item* temp = head;
    Item* prev = NULL;

    while (temp && temp->id != id) {
        prev = temp;
        temp = temp->next;
    }

    if (!temp) {
        cout << "Item Not Found!\n";
        return;
    }

    if (!prev)
        head = temp->next;
    else
        prev->next = temp->next;

    delete temp;
    cout << "Item Deleted!\n";
}

// SORT BY PRICE (BUBBLE SORT) 
void sortByPrice() {
    if (!head) return;

    for (Item* i = head; i->next; i = i->next) {
        for (Item* j = i->next; j; j = j->next) {
            if (i->price > j->price) {
                swap(i->id, j->id);
                swap(i->name, j->name);
                swap(i->price, j->price);
                swap(i->quantity, j->quantity);
            }
        }
    }
    cout << "Items Sorted by Price!\n";
}

// QUEUE BILLING
void addToBill(string name, float price, int qty) {
    BillItem* newBill = new BillItem{name, price, qty, NULL};

    if (!rear)
        front = rear = newBill;
    else {
        rear->next = newBill;
        rear = newBill;
    }
}

// GENERATE BILL
void generateBill() {
    int id, qty;
    float total = 0;

    while (true) {
        cout << "Enter Item ID (0 to finish): ";
        cin >> id;
        if (id == 0) break;

        Item* item = searchItem(id);
        if (!item || item->quantity == 0) {
            cout << "Invalid Item / Out of Stock\n";
            continue;
        }

        cout << "Enter Quantity: ";
        cin >> qty;

        if (qty > item->quantity) {
            cout << "Not Enough Stock!\n";
            continue;
        }

        item->quantity -= qty;
        addToBill(item->name, item->price, qty);
        total += item->price * qty;
    }

    cout << "\n----- BILL -----\n";
    BillItem* temp = front;
    while (temp) {
        cout << temp->name << " x" << temp->qty
             << " = " << temp->price * temp->qty << endl;
        temp = temp->next;
    }
    cout << "Total Bill: " << total << endl;

    // PUSH TO STACK
    static int orderID = 1;
    Order* newOrder = new Order{orderID++, total, orderTop};
    orderTop = newOrder;

    // Clear Queue
    front = rear = NULL;
}

// DISPLAY ORDER HISTORY 
void showOrders() {
    if (!orderTop) {
        cout << "No Orders Yet!\n";
        return;
    }

    Order* temp = orderTop;
    while (temp) {
        cout << "Order #" << temp->orderID
             << " | Total: " << temp->total << endl;
        temp = temp->next;
    }
}

// MAIN 
int main() {
    int choice;

    do {
        cout << "\n--- Grocery Management System ---\n";
        cout << "1. Add Item\n";
        cout << "2. Display Items\n";
        cout << "3. Update Item\n";
        cout << "4. Delete Item\n";
        cout << "5. Sort Items by Price\n";
        cout << "6. Generate Bill\n";
        cout << "7. Order History\n";
        cout << "0. Exit\n";
        cout << "Enter Choice: ";
        cin >> choice;

        switch (choice) {
        case 1: addItem(); break;
        case 2: displayItems(); break;
        case 3: updateItem(); break;
        case 4: deleteItem(); break;
        case 5: sortByPrice(); break;
        case 6: generateBill(); break;
        case 7: showOrders(); break;
        case 0: cout << "Exiting...\n"; break;
        default: cout << "Invalid Choice!\n";
        }
    } while (choice != 0);

    return 0;
}