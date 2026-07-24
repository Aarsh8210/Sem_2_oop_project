// AIM: Smart Home System with Rooms using OOP + Exception Handling

#include <iostream>
using namespace std;

// ========== BASE CLASS ==========
class Device {
protected:
    string name;
    bool status;

public:
    Device(string n) {
        name = n;
        status = false;
    }

    virtual void operate(int action) {
        if (action == 1) {
            if (status)
                cout << name << " is already ON\n";
            else {
                status = true;
                cout << name << " turned ON\n";
            }
        }
        else if (action == 2) {
            if (!status)
                cout << name << " is already OFF\n";
            else {
                status = false;
                cout << name << " turned OFF\n";
            }
        }
        else {
            throw "Invalid Action!";
        }
    }

    void showStatus() {
        cout << name << " : " << (status ? "ON" : "OFF") << endl;
    }

    string getName() {
        return name;
    }

    virtual ~Device() {}
};

// ========== INHERITANCE ==========
class Light : public Device {
public:
    Light(string n) : Device(n) {}
};

class Fan : public Device {
public:
    Fan(string n) : Device(n) {}
};

// ========== ROOM CLASS ==========
class Room {
private:
    string roomName;
    Device* devices[5];
    int count;

public:
    Room(string n) {
        roomName = n;
        count = 0;
    }

    string getName() {
        return roomName;
    }

    void addDevice(Device* d) {
        if (count >= 5)
            throw "Room is full!";
        devices[count++] = d;
    }

    void showDevices() {
        if (count == 0)
            throw "No devices!";
        for (int i = 0; i < count; i++) {
            cout << "   [" << i + 1 << "] ";
            devices[i]->showStatus();
        }
    }

    void controlAll(int action) {
        if (count == 0)
            throw "No devices!";
        cout << "\nApplying action to all devices...\n";
        for (int i = 0; i < count; i++)
            devices[i]->operate(action);
    }

    Device* getDevice(int index) {
        if (index < 0 || index >= count)
            throw "Invalid device!";
        return devices[index];
    }

    void removeDevice(int index) {
        if (count == 0)
            throw "No devices to remove!";

        if (index < 0 || index >= count)
            throw "Invalid device index!";

        delete devices[index];

        for (int i = index; i < count - 1; i++)
            devices[i] = devices[i + 1];

        count--;

        cout << "Device removed successfully!\n";
    }

    ~Room() {
        for (int i = 0; i < count; i++)
            delete devices[i];
    }
};

// ========== MAIN ==========
int main() {

    Room* rooms[3];
    int roomCount = 0;

    int choice;

    while (true) {

        cout << "\n====================================\n";
        cout << "        SMART HOME SYSTEM\n";
        cout << "====================================\n";
        cout << "1. Add Room\n";
        cout << "2. Add Device\n";
        cout << "3. Show Rooms & Devices\n";
        cout << "4. Control Device\n";
        cout << "5. Control Entire Room\n";
        cout << "6. Remove Device\n";
        cout << "7. Exit\n";
        cout << "------------------------------------\n";
        cout << "Enter choice: ";

        cin >> choice;

        try {

            // ===== ADD ROOM =====
            if (choice == 1) {

                if (roomCount >= 3)
                    throw "Room limit reached!";

                string name;
                cout << "Enter room name: ";
                cin.ignore(1000, '\n');
                getline(cin, name);

                rooms[roomCount++] = new Room(name);
                cout << "Room added successfully!\n";
            }

            // ===== ADD DEVICE =====
            else if (choice == 2) {

                if (roomCount == 0)
                    throw "No rooms available!";

                cout << "\nAvailable Rooms:\n";
                for (int i = 0; i < roomCount; i++)
                    cout << i + 1 << ". " << rooms[i]->getName() << endl;

                int r;
                cout << "\nSelect room: ";
                cin >> r;

                if (r < 1 || r > roomCount)
                    throw "Invalid room!";

                cout << "\nDevice Types:\n1. Light\n2. Fan\n";
                int type;
                cout << "Select device type: ";
                cin >> type;

                int qty;
                cout << "How many devices to add: ";
                cin >> qty;

                if (qty <= 0)
                    throw "Invalid quantity!";

                for (int i = 0; i < qty; i++) {
                    if (type == 1)
                        rooms[r - 1]->addDevice(new Light("Light"));
                    else if (type == 2)
                        rooms[r - 1]->addDevice(new Fan("Fan"));
                    else
                        throw "Invalid device type!";
                }

                cout << qty << " device(s) added successfully!\n";
            }

            // ===== SHOW ROOMS =====
            else if (choice == 3) {

                if (roomCount == 0)
                    throw "No rooms created!";

                cout << "\n===== ROOM STATUS =====\n";
                for (int i = 0; i < roomCount; i++) {
                    cout << "\nRoom: " << rooms[i]->getName() << endl;
                    try {
                        rooms[i]->showDevices();
                    } catch (...) {
                        cout << "   (No devices)\n";
                    }
                }
            }

            // ===== CONTROL DEVICE =====
            else if (choice == 4) {

                if (roomCount == 0)
                    throw "No rooms!";

                cout << "\nSelect Room:\n";
                for (int i = 0; i < roomCount; i++)
                    cout << i + 1 << ". " << rooms[i]->getName() << endl;

                int r;
                cin >> r;

                if (r < 1 || r > roomCount)
                    throw "Invalid room!";

                rooms[r - 1]->showDevices();

                int d, action;
                cout << "Select device: ";
                cin >> d;

                Device* dev = rooms[r - 1]->getDevice(d - 1);

                cout << "1. Turn ON\n2. Turn OFF\n";
                cin >> action;

                dev->operate(action);
            }

            // ===== CONTROL ROOM =====
            else if (choice == 5) {

                if (roomCount == 0)
                    throw "No rooms!";

                cout << "\nSelect Room:\n";
                for (int i = 0; i < roomCount; i++)
                    cout << i + 1 << ". " << rooms[i]->getName() << endl;

                int r;
                cin >> r;

                if (r < 1 || r > roomCount)
                    throw "Invalid room!";

                cout << "1. Turn ALL ON\n2. Turn ALL OFF\n";
                int action;
                cin >> action;

                rooms[r - 1]->controlAll(action);
            }

            // ===== REMOVE DEVICE =====
            else if (choice == 6) {

                if (roomCount == 0)
                    throw "No rooms!";

                cout << "\nSelect Room:\n";
                for (int i = 0; i < roomCount; i++)
                    cout << i + 1 << ". " << rooms[i]->getName() << endl;

                int r;
                cin >> r;

                if (r < 1 || r > roomCount)
                    throw "Invalid room!";

                rooms[r - 1]->showDevices();

                int d;
                cout << "Select device to remove: ";
                cin >> d;

                rooms[r - 1]->removeDevice(d - 1);
            }

            // ===== EXIT =====
            else if (choice == 7) {
                cout << "\nExiting Smart Home System...\n";
                break;
            }

            else {
                throw "Invalid menu!";
            }

        }
        catch (const char* msg) {
            cout << "\nError: " << msg << endl;
        }
    }

    // cleanup
    for (int i = 0; i < roomCount; i++)
        delete rooms[i];

    return 0;
}