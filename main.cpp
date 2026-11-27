#include <iostream>
#include <vector>
#include <string>
#include <iomanip>
using namespace std;

// MODULE 1: Room Class
class Room {
private:
    int roomNumber;
    string roomType;
    double price;
    string status;

public:
    Room(int number, string type, double cost) {
        roomNumber = number;
        roomType = type;
        price = cost;
        status = "Available";
    }

    int getRoomNumber() {
        return roomNumber;
    }

    string getRoomType() {
        return roomType;
    }

    double getPrice() {
        return price;
    }

    string getStatus() {
        return status;
    }

    void setDetails(string type, double cost) {
        roomType = type;
        price = cost;
    }

    void setStatus(string s) {
        status = s;
    }

    void displayRoom() {
        cout << left << setw(12) << roomNumber
             << setw(15) << roomType
             << setw(12) << price
             << status << endl;
    }
};

// Guest Class
class Guest {
private:
    string name;
    string phone;
    int roomNumber;
    int nights;
    double amountPaid;

public:
    Guest(string n, string p, int r, int d) {
        name = n;
        phone = p;
        roomNumber = r;
        nights = d;
        amountPaid = 0;
    }

    string getName() {
        return name;
    }

    int getRoomNumber() {
        return roomNumber;
    }

    int getNights() {
        return nights;
    }

    double getAmountPaid() {
        return amountPaid;
    }

    void addPayment(double amount) {
        amountPaid += amount;
    }

    void displayGuest() {
        cout << "Guest Name: " << name << endl;
        cout << "Phone: " << phone << endl;
        cout << "Room Number: " << roomNumber << endl;
        cout << "Number of Nights: " << nights << endl;
    }
};

// HOTEL MANAGEMENT SYSTEM
class HotelManagementSystem {
private:
    vector<Room> rooms;
    vector<Guest> guests;

    Room* findRoom(int number) {
        for (auto &room : rooms) {
            if (room.getRoomNumber() == number)
                return &room;
        }
        return nullptr;
    }

    Guest* findGuest(int number) {
        for (auto &guest : guests) {
            if (guest.getRoomNumber() == number)
                return &guest;
        }
        return nullptr;
    }

public:

    // MODULE 1: Add Room Details
    void addRoom() {
        int number;
        string type;
        double price;

        cout << "Enter Room Number: ";
        cin >> number;

        if (findRoom(number) != nullptr) {
            cout << "Room already exists!\n";
            return;
        }

        cout << "Enter Room Type (Single/Double/Deluxe): ";
        cin >> type;

        cout << "Enter Price Per Night: ";
        cin >> price;

        if (price <= 0) {
            cout << "Invalid price!\n";
            return;
        }

        rooms.emplace_back(number, type, price);

        cout << "Room added successfully!\n";
    }

    // MODULE 1: Display Room Details
    void displayRooms() {
        if (rooms.empty()) {
            cout << "No rooms available.\n";
            return;
        }

        cout << "\nROOM DETAILS\n";
        cout << left << setw(12) << "Room No."
             << setw(15) << "Room Type"
             << setw(12) << "Price"
             << "Status\n";

        for (auto &room : rooms) {
            room.displayRoom();
        }
    }

    // MODULE 1: Update Room Details
    void updateRoom() {
        int number;
        string type;
        double price;

        cout << "Enter Room Number to Update: ";
        cin >> number;

        Room* room = findRoom(number);

        if (room == nullptr) {
            cout << "Room not found!\n";
            return;
        }

        if (room->getStatus() != "Available") {
            cout << "Only available rooms can be updated.\n";
            return;
        }

        cout << "Enter New Room Type: ";
        cin >> type;

        cout << "Enter New Price: ";
        cin >> price;

        if (price <= 0) {
            cout << "Invalid price!\n";
            return;
        }

        room->setDetails(type, price);

        cout << "Room details updated successfully!\n";
    }

    // MODULE 2: Check Room Availability
    void checkAvailability() {
        bool found = false;

        cout << "\nAVAILABLE ROOMS\n";

        for (auto &room : rooms) {
            if (room.getStatus() == "Available") {
                room.displayRoom();
                found = true;
            }
        }

        if (!found)
            cout << "No rooms currently available.\n";
    }

    // MODULE 2: Book Room
    void bookRoom() {
        int number, nights;
        string name, phone;

        checkAvailability();

        cout << "\nEnter Room Number to Book: ";
        cin >> number;

        Room* room = findRoom(number);

        if (room == nullptr || room->getStatus() != "Available") {
            cout << "Room is not available!\n";
            return;
        }

        cout << "Enter Guest Name: ";
        getline(cin >> ws, name);

        cout << "Enter Phone Number: ";
        cin >> phone;

        cout << "Enter Number of Nights: ";
        cin >> nights;

        if (nights <= 0) {
            cout << "Invalid number of nights!\n";
            return;
        }

        guests.emplace_back(name, phone, number, nights);
        room->setStatus("Booked");

        cout << "\nRoom booked successfully!\n";
    }

    // MODULE 3: Guest Check-in
    void checkIn() {
        int number;

        cout << "Enter Room Number for Check-in: ";
        cin >> number;

        Room* room = findRoom(number);
        Guest* guest = findGuest(number);

        if (room == nullptr || guest == nullptr ||
            room->getStatus() != "Booked") {
            cout << "No booked guest found for this room!\n";
            return;
        }

        room->setStatus("Occupied");

        cout << "Guest checked in successfully!\n";
        guest->displayGuest();
    }

    // MODULE 4: Calculate Bill and Payment
    void calculateBill() {
        int number;

        cout << "Enter Room Number: ";
        cin >> number;

        Room* room = findRoom(number);
        Guest* guest = findGuest(number);

        if (room == nullptr || guest == nullptr ||
            room->getStatus() != "Occupied") {
            cout << "No checked-in guest found!\n";
            return;
        }

        double totalBill = room->getPrice() * guest->getNights();

        cout << fixed << setprecision(2);
        cout << "\n----- BILL DETAILS -----\n";
        guest->displayGuest();

        cout << "Price Per Night: Rs. "
             << room->getPrice() << endl;

        cout << "Total Bill: Rs. "
             << totalBill << endl;

        cout << "Already Paid: Rs. "
             << guest->getAmountPaid() << endl;

        double balance = totalBill - guest->getAmountPaid();

        if (balance <= 0) {
            cout << "Payment is already complete.\n";
            return;
        }

        cout << "Remaining Amount: Rs. "
             << balance << endl;

        double payment;

        cout << "Enter Payment Amount: Rs. ";
        cin >> payment;

        if (payment <= 0) {
            cout << "Invalid payment amount!\n";
            return;
        }

        guest->addPayment(payment);

        cout << "\nPayment recorded successfully!\n";

        if (guest->getAmountPaid() >= totalBill) {
            cout << "Payment completed successfully!\n";
            cout << "Change: Rs. "
                 << guest->getAmountPaid() - totalBill << endl;
        } else {
            cout << "Remaining Balance: Rs. "
                 << totalBill - guest->getAmountPaid() << endl;
        }
    }

    // MODULE 3: Guest Check-out
    void checkOut() {
        int number;

        cout << "Enter Room Number for Check-out: ";
        cin >> number;

        Room* room = findRoom(number);
        Guest* guest = findGuest(number);

        if (room == nullptr || guest == nullptr ||
            room->getStatus() != "Occupied") {
            cout << "No checked-in guest found!\n";
            return;
        }

        double totalBill = room->getPrice() * guest->getNights();

        if (guest->getAmountPaid() < totalBill) {
            cout << "Payment is not complete!\n";
            cout << "Please complete payment before check-out.\n";
            cout << "Remaining Balance: Rs. "
                 << totalBill - guest->getAmountPaid() << endl;
            return;
        }

        cout << "\nGuest checked out successfully!\n";
        cout << "Final Bill: Rs. " << totalBill << endl;

        room->setStatus("Available");

        for (auto it = guests.begin(); it != guests.end(); ++it) {
            if (it->getRoomNumber() == number) {
                guests.erase(it);
                break;
            }
        }

        cout << "Room is now available for booking.\n";
    }

    // MAIN MENU
    void menu() {
        int choice;

        do {
            cout << "\n========== HOTEL MANAGEMENT SYSTEM ==========\n";
            cout << "1. Manage Room Details\n";
            cout << "2. Check Availability and Book Rooms\n";
            cout << "3. Guest Check-in and Check-out\n";
            cout << "4. Calculate Bills and Payments\n";
            cout << "5. Exit\n";

            cout << "Enter Your Choice: ";
            cin >> choice;

            switch (choice) {
                case 1: {
                    int option;
                    cout << "\n1. Add Room\n";
                    cout << "2. Display Rooms\n";
                    cout << "3. Update Room\n";
                    cout << "Enter Choice: ";
                    cin >> option;

                    if (option == 1)
                        addRoom();
                    else if (option == 2)
                        displayRooms();
                    else if (option == 3)
                        updateRoom();
                    else
                        cout << "Invalid choice!\n";
                    break;
                }

                case 2: {
                    int option;
                    cout << "\n1. Check Availability\n";
                    cout << "2. Book Room\n";
                    cout << "Enter Choice: ";
                    cin >> option;

                    if (option == 1)
                        checkAvailability();
                    else if (option == 2)
                        bookRoom();
                    else
                        cout << "Invalid choice!\n";
                    break;
                }

                case 3: {
                    int option;
                    cout << "\n1. Guest Check-in\n";
                    cout << "2. Guest Check-out\n";
                    cout << "Enter Choice: ";
                    cin >> option;

                    if (option == 1)
                        checkIn();
                    else if (option == 2)
                        checkOut();
                    else
                        cout << "Invalid choice!\n";
                    break;
                }

                case 4:
                    calculateBill();
                    break;

                case 5:
                    cout << "Thank you for using Hotel Management System!\n";
                    break;

                default:
                    cout << "Invalid choice! Try again.\n";
            }

        } while (choice != 5);
    }
};

// MAIN FUNCTION
int main() {
    HotelManagementSystem hotel;

    hotel.menu();

    return 0;
}
