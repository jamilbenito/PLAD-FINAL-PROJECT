#include <iostream>
#include <fstream>
#include <string>
#include <cstdlib>
using namespace std;

void display(){
	cout<<"=============================================\n";
	cout<<"      EVENTS AND TICKET BOOKING SYSTEM\n";
	cout<<"=============================================\n";
}

bool logging_in_organizer(){
	display();
	string username, password, user, pass;

	cout<<"Enter username: "; cin>>username;
    cout<<"Enter password: "; cin>>password;

	ifstream read(username + "_organizer" + ".txt");
	getline(read, user);
	getline(read, pass);
	if (user == username && pass == password)
	{
		return true;
		
	}
	else {
		return false;
		
	}
	
}

bool logging_in_guest(){
	display();
	string username, password, user, pass;

	cout<<"Enter username: "; cin>>username;
    cout<<"Enter password: "; cin>>password;

	ifstream read(username + "_guest" + ".txt");
	getline(read, user);
	getline(read, pass);
	if (user == username && pass == password)
	{
		return true;
		
	}
	else {
		return false;
	}
	
	
}

//organizer panel functions
bool add_events(){
	system("cls");
	display();

	string event_name{};
	double event_price{};

	cout<<"ENTER EVENT NAME: "; cin>>event_name;
	cout<<"ENTER PRICE: "; cin>>event_price;

	ofstream file;
	file.open(event_name + "_event" + ".txt");
	file << event_name << endl << event_price;
	file.close();
	return true;
}

void display_events(){
	return;
}

void view_all_bookings(){
	return;
}
void check_earnings(){

}


void register_account_organizer(){
	system("cls");
	display();
	string username, password;
	cout<<"ENTER USERNAME: "; cin>>username;
	cout<<"ENTER PASSWORD: "; cin>>password;

	ofstream file;
	file.open(username + "_organizer" + ".txt");
	file << username<< endl << password;
	file.close();
	cout<<"REGISTERED SUCCCESSFULLY!\n";
	system("pause");
	system("cls");

}

void register_account_guest(){
	system("cls");
	display();
	string username, password;
	cout<<"ENTER USERNAME: "; cin>>username;
	cout<<"ENTER PASSWORD: "; cin>>password;

	ofstream file;
	file.open(username + "_guest" + ".txt");
	file << username<< endl << password;
	file.close();
	cout<<"REGISTERED SUCCCESSFULLY!\n";
	system("pause");
	system("cls");
}

void organizer_panel() {
	while (true)
	{
		int choice{};
		system("cls");
		display();
		cout << "1. VIEW EVENTS\n";
    	cout << "2. ADD EVENTS\n";
    	cout << "3. VIEW ALL BOOKINGS\n";
    	cout << "4. CHECK EARNINGS\n";
		cout << "5. LOGOUT\n";
    	cout << "ENTER ACTION(1-5): "; cin>>choice;

		if (choice == 1) {
			display_events();
		}
		else if(choice == 2) {
			bool add_event = add_events();
			if (add_event == true) {
				cout<<"EVENT ADDED SUCCESSFULLY!"<<endl;
				system("pause");
			}
			else {
				cout<<"FAILED!"<<endl;
			}
		}
		else if(choice == 3) {
			return;
		}
		else if(choice == 4) {
			return;
		}
		else if (choice == 5) {
			system("cls");
			break;
		}
		else {
			return;
		}
	}
	
}

void guest_panel() {
	int choice{};
	system("cls");
	display();
	cout << "1. VIEW AVAILABLE EVENTS\n";
    cout << "2. BOOK A TICKET\n";
    cout << "3. VIEW ALL BOOKINGS\n";
    cout << "4. DEPOSIT MONEY\n";
	cout << "5. LOGOUT\n";
    cout << "ENTER ACTION(1-5): "; cin>>choice;

}


int main(){
	while (true)
	{
		display();
		int choice{};
		cout<<"1. LOGIN"<<endl;
		cout<<"2. CREATE ACCOUNT"<<endl;
		cout<<"3. EXIT"<<endl;
		cout<<"ENTER ACTION(1-3): "; cin>>choice;

		if (choice == 1) {
			system("cls");
			display();
			int login_choice;
			cout<<"LOGIN AS\n";
			cout<<"1. CUSTOMER/GUEST\n";
			cout<<"2. ORGANIZER\n";
			cout<<"ENTER ACTION(1-2): "; cin>>login_choice;

			if (login_choice == 1) {
				system("cls");
				bool status_one = logging_in_guest();
				if (!status_one) {
					system("cls");
					cout<<"LOGIN FAILED, TRY AGAIN!\n";
					system("pause");
				}
				else {
					system("cls");
					cout<<"LOGIN SUCCESSFUL!\n";
					system("pause");
					guest_panel();		
				}
			
			}
			else if(login_choice == 2) {
				system("cls");
				bool status_two = logging_in_organizer();
				if (!status_two) {
					system("cls");
					cout<<"LOGIN FAILED, TRY AGAIN!\n";
					system("pause");
				
				}
				else {
					system("cls");
					cout<<"LOGIN SUCCESSFUL!\n";
					system("pause");
					organizer_panel();
				}
			
			}
		

		}
		else if (choice == 2) {
			system("cls");
			display();
			int register_choice;
			cout<<"REGISTER AS\n";
			cout<<"1. CUSTOMER/GUEST\n";
			cout<<"2. ORGANIZER\n";
			cout<<"ENTER ACTION(1-2): "; cin>>register_choice;

			if (register_choice == 1) {
				register_account_guest();
				main();
			}
			else if(register_choice == 2) {
				register_account_organizer();
				main();
			}
		
		}
		else if (choice == 3) {
			system("cls");
			return 0;
		}
	}
	
}

