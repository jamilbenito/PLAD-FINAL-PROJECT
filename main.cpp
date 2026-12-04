#include <iostream>
#include <fstream>
#include <string>
#include <cstdlib>
#include <limits>
using namespace std;

// Structs to organize data cleanly
struct Event {
    string name;
    double price;
};

struct Booking {
    string guest_username;
    string event_name;
    double price_paid;
};

int read_int(const string& prompt) {
    int value;
    while (true) {
        cout << prompt;
        if (cin >> value) {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return value;
        }
        cout << "invalid input! enter a number.\n";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
}

double read_double(const string& prompt) {
    double value;
    while (true) {
        cout << prompt;
        if (cin >> value) {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return value;
        }
        cout << "invalid input! enter a valid amount.\n";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
}

void display() {
    cout << "=============================================\n";
    cout << "      EVENTS AND TICKET BOOKING SYSTEM\n";
    cout << "=============================================\n";
}

// Helper to get guest balance from their file
double get_guest_balance(const string& username) {
    ifstream read(username + "_guest.txt");
    string user, pass;
    double balance = 0.0;
    if (read.is_open()) {
        getline(read, user);
        getline(read, pass);
        read >> balance;
        read.close();
    }
    return balance;
}

// Helper to update guest balance in their file
void update_guest_balance(const string& username, double new_balance) {
    ifstream read(username + "_guest.txt");
    string user, pass;
    if (read.is_open()) {
        getline(read, user);
        getline(read, pass);
        read.close();
    }

    ofstream write(username + "_guest.txt");
    if (write.is_open()) {
        write << user << '\n' << pass << '\n' << new_balance << '\n';
        write.close();
    }
}

// Login functions (now pass logged_in_user by reference)
bool logging_in_organizer(string& logged_in_user) {
    display();
    string username, password, user, pass;

    cout << "Enter username: ";
    getline(cin >> ws, username);
    cout << "Enter password: ";
    getline(cin, password);

    ifstream read(username + "_organizer.txt");
    if (!read.is_open()) return false;

    getline(read, user);
    getline(read, pass);
    read.close();

    if (user == username && pass == password) {
        logged_in_user = username;
        return true;
    }
    return false;
}

bool logging_in_guest(string& logged_in_user) {
    display();
    string username, password, user, pass;

    cout << "Enter username: ";
    getline(cin >> ws, username);
    cout << "Enter password: ";
    getline(cin, password);

    ifstream read(username + "_guest.txt");
    if (!read.is_open()) return false;

    getline(read, user);
    getline(read, pass);
    read.close();

    if (user == username && pass == password) {
        logged_in_user = username;
        return true;
    }
    return false;
}

// Registration functions
void register_account_organizer() {
    system("cls");
    display();
    string username, password;
    cout << "ENTER USERNAME: ";
    getline(cin >> ws, username);
    cout << "ENTER PASSWORD: ";
    getline(cin, password);

    ofstream file(username + "_organizer.txt");
    file << username << '\n' << password << '\n';
    file.close();

    cout << "REGISTERED SUCCESSFULLY!\n";
    system("pause");
    system("cls");
}

void register_account_guest() {
    system("cls");
    display();
    string username, password;
    cout << "ENTER USERNAME: ";
    getline(cin >> ws, username);
    cout << "ENTER PASSWORD: ";
    getline(cin, password);

    // Save username, password, and starting balance of 0.0
    ofstream file(username + "_guest.txt");
    file << username << '\n' << password << '\n' << 0.0 << '\n';
    file.close();

    cout << "REGISTERED SUCCESSFULLY!\n";
    system("pause");
    system("cls");
}

// Shared Event & Booking functions
bool add_events() {
    system("cls");
    display();

    Event newEvent;
    cout << "ENTER EVENT NAME: ";
    getline(cin >> ws, newEvent.name);
    newEvent.price = read_double("ENTER PRICE: ");

    ofstream file("events.txt", ios::app);
    if (file.is_open()) {
        file << newEvent.name << '\n' << newEvent.price << '\n';
        file.close();
        return true;
    }
    return false;
}

void display_events() {
    system("cls");
    display();

    ifstream file("events.txt");
    if (!file.is_open()) {
        cout << "No events available yet!\n";
        system("pause");
        return;
    }

    Event temp;
    int count = 1;
    cout << "AVAILABLE EVENTS:\n";
    cout << "---------------------------------------------\n";
    while (getline(file, temp.name) && (file >> temp.price)) {
        file.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << count << ". " << temp.name << " - $" << temp.price << '\n';
        count++;
    }
    file.close();

    if (count == 1) cout << "No events available yet!\n";
    cout << "---------------------------------------------\n";
    system("pause");
}

void view_all_bookings(const string& filter_guest = "") {
    system("cls");
    display();

    ifstream file("bookings.txt");
    if (!file.is_open()) {
        cout << "No bookings found yet!\n";
        system("pause");
        return;
    }

    Booking b;
    int count = 1;
    cout << (filter_guest.empty() ? "ALL BOOKINGS:\n" : "YOUR BOOKINGS:\n");
    cout << "---------------------------------------------\n";

    while (getline(file, b.guest_username) && getline(file, b.event_name) && (file >> b.price_paid)) {
        file.ignore(numeric_limits<streamsize>::max(), '\n');
        if (filter_guest.empty() || b.guest_username == filter_guest) {
            cout << count << ". Guest: " << b.guest_username
                 << " | Event: " << b.event_name
                 << " | Paid: $" << b.price_paid << '\n';
            count++;
        }
    }
    file.close();

    if (count == 1) cout << "No bookings found!\n";
    cout << "---------------------------------------------\n";
    system("pause");
}

void check_earnings() {
    system("cls");
    display();

    ifstream file("bookings.txt");
    double total_earnings = 0.0;
    int tickets_sold = 0;

    if (file.is_open()) {
        Booking b;
        while (getline(file, b.guest_username) && getline(file, b.event_name) && (file >> b.price_paid)) {
            file.ignore(numeric_limits<streamsize>::max(), '\n');
            total_earnings += b.price_paid;
            tickets_sold++;
        }
        file.close();
    }

    cout << "TOTAL TICKETS SOLD : " << tickets_sold << '\n';
    cout << "TOTAL EARNINGS     : $" << total_earnings << '\n';
    cout << "---------------------------------------------\n";
    system("pause");
}

// Guest-specific actions
void deposit_money(const string& username) {
    system("cls");
    display();

    double current_balance = get_guest_balance(username);

    cout << "CURRENT BALANCE: $" << current_balance << '\n';
    double amount = read_double("ENTER AMOUNT TO DEPOSIT: $");

    if (amount > 0) {
        update_guest_balance(username, current_balance + amount);
        cout << "DEPOSIT SUCCESSFUL! NEW BALANCE: $" << (current_balance + amount) << '\n';
    } else {
        cout << "INVALID AMOUNT!\n";
    }
    system("pause");
}

void book_ticket(const string& username) {
    system("cls");
    display();

    ifstream file("events.txt");
    if (!file.is_open()) {
        cout << "No events available to book!\n";
        system("pause");
        return;
    }

    double balance = get_guest_balance(username);
    cout << "YOUR BALANCE: $" << balance << "\n\n";

    // First pass: display numbered events and count total
    Event temp;
    int total_events = 0;
    while (getline(file, temp.name) && (file >> temp.price)) {
        file.ignore(numeric_limits<streamsize>::max(), '\n');
        total_events++;
        cout << total_events << ". " << temp.name << " - $" << temp.price << '\n';
    }
    file.close();

    if (total_events == 0) {
        cout << "No events available to book!\n";
        system("pause");
        return;
    }

    int choice = read_int("\nSELECT EVENT NUMBER TO BOOK (0 to cancel): ");
    if (choice < 1 || choice > total_events) {
        return;
    }

    // Second pass: read up to the selected event
    Event selected;
    int index = 0;
    ifstream file2("events.txt");
    while (file2.is_open() && getline(file2, temp.name) && (file2 >> temp.price)) {
        file2.ignore(numeric_limits<streamsize>::max(), '\n');
        index++;
        if (index == choice) {
            selected = temp;
            break;
        }
    }
    file2.close();

    if (balance < selected.price) {
        cout << "INSUFFICIENT BALANCE! Please deposit more money first.\n";
        system("pause");
        return;
    }

    // Deduct balance and record booking
    update_guest_balance(username, balance - selected.price);

    ofstream booking_file("bookings.txt", ios::app);
    if (booking_file.is_open()) {
        booking_file << username << '\n' << selected.name << '\n' << selected.price << '\n';
        booking_file.close();
    }

    cout << "TICKET BOOKED FOR '" << selected.name << "'!\n";
    cout << "REMAINING BALANCE: $" << (balance - selected.price) << '\n';
    system("pause");
}

// Panels
void organizer_panel() {
    while (true) {
        system("cls");
        display();
        cout << "1. VIEW EVENTS\n";
        cout << "2. ADD EVENTS\n";
        cout << "3. VIEW ALL BOOKINGS\n";
        cout << "4. CHECK EARNINGS\n";
        cout << "5. LOGOUT\n";
        int choice = read_int("ENTER ACTION(1-5): ");

        if (choice == 1) {
            display_events();
        }
        else if (choice == 2) {
            if (add_events()) {
                cout << "EVENT ADDED SUCCESSFULLY!\n";
            } else {
                cout << "FAILED TO ADD EVENT!\n";
            }
            system("pause");
        }
        else if (choice == 3) {
            view_all_bookings();
        }
        else if (choice == 4) {
            check_earnings();
        }
        else if (choice == 5) {
            system("cls");
            break;
        }
        else {
            cout << "INVALID CHOICE!\n";
            system("pause");
        }
    }
}

void guest_panel(const string& username) {
    while (true) {
        system("cls");
        display();
        cout << "WELCOME, " << username << " | BALANCE: $" << get_guest_balance(username) << '\n';
        cout << "---------------------------------------------\n";
        cout << "1. VIEW AVAILABLE EVENTS\n";
        cout << "2. BOOK A TICKET\n";
        cout << "3. VIEW MY BOOKINGS\n";
        cout << "4. DEPOSIT MONEY\n";
        cout << "5. LOGOUT\n";
        int choice = read_int("ENTER ACTION(1-5): ");

        if (choice == 1) {
            display_events();
        }
        else if (choice == 2) {
            book_ticket(username);
        }
        else if (choice == 3) {
            view_all_bookings(username);
        }
        else if (choice == 4) {
            deposit_money(username);
        }
        else if (choice == 5) {
            system("cls");
            break;
        }
        else {
            cout << "INVALID CHOICE!\n";
            system("pause");
        }
    }
}

int main() {
    while (true) {
        system("cls");
        display();
        cout << "1. LOGIN\n";
        cout << "2. CREATE ACCOUNT\n";
        cout << "3. EXIT\n";
        int choice = read_int("ENTER ACTION(1-3): ");

        if (choice == 1) {
            system("cls");
            display();
            cout << "LOGIN AS\n";
            cout << "1. CUSTOMER/GUEST\n";
            cout << "2. ORGANIZER\n";
            int login_choice = read_int("ENTER ACTION(1-2): ");

            if (login_choice == 1) {
                system("cls");
                string guest_user;
                if (!logging_in_guest(guest_user)) {
                    system("cls");
                    cout << "LOGIN FAILED, TRY AGAIN!\n";
                    system("pause");
                } else {
                    system("cls");
                    cout << "LOGIN SUCCESSFUL!\n";
                    system("pause");
                    guest_panel(guest_user);
                }
            }
            else if (login_choice == 2) {
                system("cls");
                string org_user;
                if (!logging_in_organizer(org_user)) {
                    system("cls");
                    cout << "LOGIN FAILED, TRY AGAIN!\n";
                    system("pause");
                } else {
                    system("cls");
                    cout << "LOGIN SUCCESSFUL!\n";
                    system("pause");
                    organizer_panel();
                }
            }
            else {
                cout << "INVALID CHOICE!\n";
                system("pause");
            }
        }
        else if (choice == 2) {
            system("cls");
            display();
            cout << "REGISTER AS\n";
            cout << "1. CUSTOMER/GUEST\n";
            cout << "2. ORGANIZER\n";
            int register_choice = read_int("ENTER ACTION(1-2): ");

            if (register_choice == 1) {
                register_account_guest();
            }
            else if (register_choice == 2) {
                register_account_organizer();
            }
            else {
                cout << "INVALID CHOICE!\n";
                system("pause");
            }
        }
        else if (choice == 3) {
            system("cls");
            return 0;
        }
        else {
            cout << "INVALID CHOICE!\n";
            system("pause");
        }
    }
}
