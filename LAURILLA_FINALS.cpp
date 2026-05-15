#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <iomanip>

using namespace std;


class Account {
private:
	
	
    int acc_id;
    string customer_name;
    string pin_code;
    double balance;

public:
    Account(int id, string name, string pin, double bal) {
        acc_id = id;
        customer_name = name;
        pin_code = pin;
        balance = bal;
    }



    string fetch_name() const { 
        return customer_name; 
    }
    
    
    
    string fetch_pin() const { 
        return pin_code; 
    }
    
    
    
    double fetch_balance() const { 
        return balance; 
    }


    void deposit(double amount) {
    	
        if (amount > 0) {
            balance += amount;
            cout << "Money added. New balance: $" << fixed << setprecision(2) << balance << "\n";
            
        }
    }

    bool withdraw(double amount) {
        if (amount <= 0) {
            
			cout << "Error: Amount must be more than 0.\n";
            return false;
        }
        
        if (amount > balance) {
        
		    cout << "Error: You do not have enough money.\n";
            return false;
        }
        
		balance -= amount;
        
		cout << "Money taken out successfully. New balance: $" << fixed << setprecision(2) << balance << "\n";
        return true;
    }

    void change_pin(string new_pin) {
        
		pin_code = new_pin;
        cout << "Your PIN has been changed.\n";
    }
    
    string to_database_row() const {
        return to_string(acc_id) + " " + customer_name + " " + pin_code + " " + to_string(balance);
    }
};





vector<Account> load_accounts(string target_file) {
    vector<Account> records;
    ifstream input_stream(target_file);

    if (!input_stream.is_open()) {
        cerr << "Error: Cannot open file (" << target_file << ").\n";
        return records;
    }

    int id;
    string name, pin;
    double current_bal;

    while (input_stream >> id >> name >> pin >> current_bal) {
        records.push_back(Account(id, name, pin, current_bal));
    }

    input_stream.close();
    return records;
}

void save_accounts(const vector<Account>& records, string target_file) {
    ofstream output_stream(target_file);
    
    if (output_stream.is_open()) {
        
		for (size_t i = 0; i < records.size(); ++i) {
            output_stream << records[i].to_database_row() << "\n";
        }
        output_stream.close();
    } 
	
	else {
        cerr << "Error: Cannot save data to " << target_file << "\n";
    }
}

int main() {
    const string DB_NAME = "atmNames.txt";
    vector<Account> active_records = load_accounts(DB_NAME);

    if (active_records.empty()) {
        cout << "Error: No user records found.\n";
        return 1;
    }

    string input_user, input_pin;
    int authenticated_index = -1;

    cout << "-----------------\n";
    cout << "       ATM       \n";
    cout << "-----------------\n";
    
    cout << "PIN: ";
    cin >> input_pin;
    
    cout << "Username: ";
    cin >> input_user;
    
    for (size_t i = 0; i < active_records.size(); ++i) {
        if (active_records[i].fetch_name() == input_user && active_records[i].fetch_pin() == input_pin) {
            authenticated_index = i;
            break;
        }
    }

    if (authenticated_index == -1) {
        cout << "Wrong username or PIN. Closing program.\n";
        return 0;
    }

    int choice = 0;
    while (choice != 5) {
        cout << "\n[ Welcome, " << active_records[authenticated_index].fetch_name() << " ]\n";
        cout << "1) Check Balance\n";
        cout << "2) Deposit Money\n";
        cout << "3) Withdraw Money\n";
        cout << "4) Change PIN\n";
        cout << "5) Exit\n";
        cout << "Choose an option: ";
        cin >> choice;

        switch (choice) {
            case 1:
                cout << "Your balance: $" << fixed << setprecision(2) 
                     << active_records[authenticated_index].fetch_balance() << "\n";
                break;
                
            case 2: {
                double dep_amt;
                cout << "Enter amount to deposit: ";
                cin >> dep_amt;
                active_records[authenticated_index].deposit(dep_amt);
                break;
            }
            
            case 3: {
                double with_amt;
                cout << "Enter amount to withdraw: ";
                cin >> with_amt;
                active_records[authenticated_index].withdraw(with_amt);
                break;
            }
            
            case 4: {
                string fresh_pin;
                cout << "Enter new PIN: ";
                cin >> fresh_pin;
                active_records[authenticated_index].change_pin(fresh_pin);
                break;
            }
            
            case 5:
                save_accounts(active_records, DB_NAME);
                cout << "Data saved. Thank you!\n";
                break;
                
            default:
                cout << "Wrong option. Try again.\n";
        }
    }

    return 0;
}