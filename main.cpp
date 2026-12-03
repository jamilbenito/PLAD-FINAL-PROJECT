#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <cstdlib>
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

    cout << "Enter username: "; cin >> username;
    cout << "Enter password: "; cin >> password;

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

    cout << "Enter username: "; cin >> username;
    cout << "Enter password: "; cin >> password;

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
    cout << "ENTER USERNAME: "; cin >> username;
    cout << "ENTER PASSWORD: "; cin >> password;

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
    cout << "ENTER USERNAME: "; cin >> username;
    cout << "ENTER PASSWORD: "; cin >> password;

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
    cin.ignore();
    cout << "ENTER EVENT NAME: ";
    getline(cin, newEvent.name);
    cout << "ENTER PRICE: ";
    cin >> newEvent.price;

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
        file.ignore();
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
        file.ignore();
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
            file.ignore();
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
    double amount = 0.0;

    cout << "CURRENT BALANCE: $" << current_balance << '\n';
    cout << "ENTER AMOUNT TO DEPOSIT: $";
    cin >> amount;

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

    // Load events into a vector so the user can pick by number
    ifstream file("events.txt");
    vector<Event> events;
    Event temp;

    if (file.is_open()) {
        while (getline(file, temp.name) && (file >> temp.price)) {
            file.ignore();
            events.push_back(temp);
        }
        file.close();
    }

    if (events.empty()) {
        cout << "No events available to book!\n";
        system("pause");
        return;
    }

    double balance = get_guest_balance(username);
    cout << "YOUR BALANCE: $" << balance << "\n\n";
    for (size_t i = 0; i < events.size(); i++) {
        cout << (i + 1) << ". " << events[i].name << " - $" << events[i].price << '\n';
    }

    int choice{};
    cout << "\nSELECT EVENT NUMBER TO BOOK (0 to cancel): ";
    cin >> choice;

    if (choice < 1 || choice > static_cast<int>(events.size())) {
        return;
    }

    Event selected = events[choice - 1];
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
        int choice{};
        system("cls");
        display();
        cout << "1. VIEW EVENTS\n";
        cout << "2. ADD EVENTS\n";
        cout << "3. VIEW ALL BOOKINGS\n";
        cout << "4. CHECK EARNINGS\n";
        cout << "5. LOGOUT\n";
        cout << "ENTER ACTION(1-5): "; cin >> choice;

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
    }
}

void guest_panel(const string& username) {
    while (true) {
        int choice{};
        system("cls");
        display();
        cout << "WELCOME, " << username << " | BALANCE: $" << get_guest_balance(username) << '\n';
        cout << "---------------------------------------------\n";
        cout << "1. VIEW AVAILABLE EVENTS\n";
        cout << "2. BOOK A TICKET\n";
        cout << "3. VIEW MY BOOKINGS\n";
        cout << "4. DEPOSIT MONEY\n";
        cout << "5. LOGOUT\n";
        cout << "ENTER ACTION(1-5): "; cin >> choice;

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
    }
}

int main() {
    while (true) {
        system("cls");
        display();
        int choice{};
        cout << "1. LOGIN\n";
        cout << "2. CREATE ACCOUNT\n";
        cout << "3. EXIT\n";
        cout << "ENTER ACTION(1-3): "; cin >> choice;

        if (choice == 1) {
            system("cls");
            display();
            int login_choice{};
            cout << "LOGIN AS\n";
            cout << "1. CUSTOMER/GUEST\n";
            cout << "2. ORGANIZER\n";
            cout << "ENTER ACTION(1-2): "; cin >> login_choice;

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
        }
        else if (choice == 2) {
            system("cls");
            display();
            int register_choice{};
            cout << "REGISTER AS\n";
            cout << "1. CUSTOMER/GUEST\n";
            cout << "2. ORGANIZER\n";
            cout << "ENTER ACTION(1-2): "; cin >> register_choice;

            if (register_choice == 1) {
                register_account_guest();
            }
            else if (register_choice == 2) {
                register_account_organizer();
            }
        }
        else if (choice == 3) {
            system("cls");
            return 0;
        }
    }
}
/* 
                        ERROR HANDLING */


void clear_input() {
    cin.clear();
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
}

void check_eof() {
    if (cin.eof()) {
        cout << "\nInput closed. Exiting.\n";
        exit(0);
    }
}

int read_int(const string& prompt, int min_val, int max_val) {
    int value{};
    while (true) {
        cout << prompt;
        if (cin >> value) {
            if (value >= min_val && value <= max_val) {
                clear_input();
                return value;
            }
            cout << "Please enter a number from " << min_val << " to " << max_val << ".\n";
        } else {
            check_eof();
            cout << "Invalid input! Numbers only, please.\n";
        }
        clear_input();
    }
}


double read_double(const string& prompt, double min_val, double max_val) {
    double value{};
    while (true) {
        cout << prompt;
        if (cin >> value) {
            if (value >= min_val && value <= max_val) {
                clear_input();
                return value;
            }
            cout << "Amount must be from " << min_val << " to " << max_val << ".\n";
        } else {
            check_eof();
            cout << "Invalid input! Numbers only, please.\n";
        }
        clear_input();
    }
}

string read_line_nonempty(const string& prompt) {
    string line;
    while (true) {
        cout << prompt;
        if (!getline(cin, line)) {
            check_eof();
            cin.clear();
            continue;
        }
        size_t start = line.find_first_not_of(" \t\r\n");
        if (start != string::npos) {
            size_t end = line.find_last_not_of(" \t\r\n");
            return line.substr(start, end - start + 1);
        }
        cout << "This field cannot be empty.\n";
    }
}


bool valid_username(const string& u) {
    if (u.empty() || u.size() > 20) return false;
    for (char c : u) {
        if (!isalnum(static_cast<unsigned char>(c)) && c != '_') return false;
    }
    return true;
}

bool file_exists(const string& filename) {
    ifstream f(filename);
    return f.good();
}
