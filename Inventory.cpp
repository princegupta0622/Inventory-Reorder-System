
#include <iostream>
#include <fstream>
#include <string>
using namespace std;

// Template function
template <class T>
T findHighest(T arr[], int size)
{
    T highest = arr[0];

    for (int i = 1; i < size; i++)
    {
        if (arr[i] > highest)
            highest = arr[i];
    }

    return highest;
}

// Item class
class Item
{
    const int itemCode;
    const int reorderLevel;

    string itemName;
    int quantity;
    double price;

    static int totalItems;

public:

    // Constructor
    Item(int code, int level, string name,
         int qty, double p)
        : itemCode(code), reorderLevel(level)
    {
        itemName = name;
        quantity = qty;
        price = p;
        totalItems++;
    }

    // Display function
    void display() const
    {
        cout << itemCode << "\t"
             << itemName << "\t"
             << quantity << "\t"
             << reorderLevel << "\t"
             << price << endl;
    }

    // Check low stock
    bool needsReorder() const
    {
        return quantity <= reorderLevel;
    }

    // Add sales
    void sell(int qty)
    {
        if (qty > 0 && qty <= quantity)
        {
            quantity -= qty;
            cout << "Sale successful!\n";
        }
        else
        {
            cout << "Invalid sale quantity!\n";
        }
    }

    // Add purchases
    void purchase(int qty)
    {
        if (qty > 0)
        {
            quantity += qty;
            cout << "Purchase successful!\n";
        }
    }

    int getQuantity() const
    {
        return quantity;
    }

    int getCode() const
    {
        return itemCode;
    }

    int getOrderQuantity() const
    {
        if (needsReorder())
            return (reorderLevel * 2) - quantity;

        return 0;
    }

    string getName() const
    {
        return itemName;
    }

    double getPrice() const
    {
        return price;
    }

    static int getTotalItems()
    {
        return totalItems;
    }
};

int Item::totalItems = 0;


// Supplier class
class Supplier
{
    string supplierName;
    string contact;

public:

    Supplier(string name, string phone)
    {
        supplierName = name;
        contact = phone;
    }

    void display() const
    {
        cout << "Supplier: " << supplierName
             << "\nContact: " << contact << endl;
    }
};


// Stock Monitor class
class StockMonitor
{
    Item* items;
    int size;

public:

    StockMonitor(Item arr[], int n)
    {
        items = arr;
        size = n;
    }

    void showInventory() const
    {
        cout << "\n--- INVENTORY REPORT ---\n";

        for (int i = 0; i < size; i++)
        {
            items[i].display();
        }
    }

    void lowStockReport() const
    {
        cout << "\n--- LOW STOCK REPORT ---\n";

        for (int i = 0; i < size; i++)
        {
            if (items[i].needsReorder())
            {
                cout << "Item: " << items[i].getName()
                     << " | Current Stock: "
                     << items[i].getQuantity()
                     << " | Suggested Order: "
                     << items[i].getOrderQuantity()
                     << endl;
            }
        }
    }

    void generatePurchaseOrder() const
    {
        ofstream file("purchase_order.txt");

        if (!file)
        {
            cout << "File creation failed!\n";
            return;
        }

        file << "PURCHASE ORDER LIST\n";
        file << "-------------------------\n";

        for (int i = 0; i < size; i++)
        {
            if (items[i].needsReorder())
            {
                file << "Item Code: "
                     << items[i].getCode()
                     << "\nItem Name: "
                     << items[i].getName()
                     << "\nOrder Quantity: "
                     << items[i].getOrderQuantity()
                     << "\n\n";
            }
        }

        file.close();

        cout << "\nPurchase order generated successfully!\n";
    }

    void showHighestStock() const
    {
        int stock[10];

        for (int i = 0; i < size; i++)
        {
            stock[i] = items[i].getQuantity();
        }

        cout << "\nHighest Stock Quantity: "
             << findHighest(stock, size) << endl;
    }
};


// Main function
int main()
{
    Item items[] =
    {
        Item(101, 10, "Keyboard", 5, 700),
        Item(102, 15, "Mouse", 25, 400),
        Item(103, 20, "Monitor", 8, 8000),
        Item(104, 12, "CPU", 30, 15000),
        Item(105, 10, "Printer", 7, 6000)
    };

    int size = sizeof(items) / sizeof(items[0]);

    Supplier supplier("ABC Suppliers", "9876543210");

    StockMonitor monitor(items, size);

    int choice, code, qty;

    do
    {
        cout << "\n===== INVENTORY REORDER SYSTEM =====\n";
        cout << "1. Display Inventory\n";
        cout << "2. Record Sale\n";
        cout << "3. Record Purchase\n";
        cout << "4. Low Stock Report\n";
        cout << "5. Generate Purchase Order\n";
        cout << "6. Show Total Items\n";
        cout << "7. Find Highest Stock\n";
        cout << "8. Supplier Details\n";
        cout << "0. Exit\n";

        cout << "\nEnter choice: ";
        cin >> choice;

        switch (choice)
        {
        case 1:
            monitor.showInventory();
            break;

        case 2:
            cout << "Enter Item Code: ";
            cin >> code;

            cout << "Enter quantity sold: ";
            cin >> qty;

            for (int i = 0; i < size; i++)
            {
                if (items[i].getCode() == code)
                {
                    items[i].sell(qty);
                    break;
                }
            }
            break;

        case 3:
            cout << "Enter Item Code: ";
            cin >> code;

            cout << "Enter purchase quantity: ";
            cin >> qty;

            for (int i = 0; i < size; i++)
            {
                if (items[i].getCode() == code)
                {
                    items[i].purchase(qty);
                    break;
                }
            }
            break;

        case 4:
            monitor.lowStockReport();
            break;

        case 5:
            monitor.generatePurchaseOrder();
            break;

        case 6:
            cout << "Total Items: "
                 << Item::getTotalItems() << endl;
            break;

        case 7:
            monitor.showHighestStock();
            break;

        case 8:
            supplier.display();
            break;

        case 0:
            cout << "Thank you for using the system!\n";
            break;

        default:
            cout << "Invalid choice!\n";
        }

    } while (choice != 0);

    return 0;
}

