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

void register_account_organizer(){
	display();
	string username, password;
	cout<<"ENTER USERNAME: "; cin>>username;
	cout<<"ENTER PASSWORD: "; cin>>password;

	ofstream file;
	file.open(username + "_organizer" + ".txt");
	file << username<< endl << password;
	file.close();
	cout<<"REGISTERED SUCCCESSFULLY!\n";
	system("cls");

}

void register_account_guest(){
	display();
	string username, password;
	cout<<"ENTER USERNAME: "; cin>>username;
	cout<<"ENTER PASSWORD: "; cin>>password;

	ofstream file;
	file.open(username + "_guest" + ".txt");
	file << username<< endl << password;
	file.close();
	cout<<"REGISTERED SUCCCESSFULLY!\n";
	system("cls");
}

void organizer_panel() {

}

void guest_panel() {

}


int main(){
	while (true)
	{
		display();
		int choice{};
		cout<<"1. LOGIN"<<endl;
		cout<<"2. CREATE ACCOUNT"<<endl;
		cout<<"3. EXIT"<<endl;
		cout<<"ENTER ACTION: "; cin>>choice;

		if (choice == 1) {
			system("cls");
			display();
			int login_choice;
			cout<<"LOGIN AS\n";
			cout<<"1. CUSTOMER/GUEST\n";
			cout<<"2. ORGANIZER\n";
			cout<<"ENTER ACTION: "; cin>>login_choice;

			if (login_choice == 1) {
				system("cls");
				bool status_one = logging_in_guest();
				if (!status_one) {
					system("cls");
					cout<<"LOGIN FAILED, TRY AGAIN!\n";
				}
				else {
					system("cls");
					cout<<"LOGIN SUCCESSFUL!\n";
				
				}
			
			}
			else if(login_choice == 2) {
				system("cls");
				bool status_two = logging_in_organizer();
				if (!status_two) {
					system("cls");
					cout<<"LOGIN FAILED, TRY AGAIN!\n";
				
				}
				else {
					system("cls");
					cout<<"LOGIN SUCCESSFUL!\n";
				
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
			cout<<"ENTER ACTION: "; cin>>register_choice;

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

