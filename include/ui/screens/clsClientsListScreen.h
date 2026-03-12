#pragma once
using namespace std;
#include <iostream>
#include "../clsScreen.h"
#include "../../../include/models/clsBankClient.h"
#include <iomanip>
class clsClientsListScreen : protected clsScreen {
    enum enOptions {SHOW = 1, ADD, DELETE, UPDATE, FIND, TRANSACTIONS, MANAGE_USERS, EXIST};
    static void _printClientData(clsBankClient client){
        cout << "   | " << left << setw(20) <<  client.getAccountNumber();
        cout << "   | " << left << setw(12) <<  client.getFirstName();
        cout << "   | " << left << setw(15) <<  client.getPhone();
        cout << "   | " << left << setw(25) <<  client.getEmail();
        cout << "   | " << left << setw(10) <<  client.getPinCode();
        cout << "   | " << left << setw(15) <<  client.getAccountBalance() << endl;   
    }
    
    public: 
        static void ShowClientsList(){
            system("cls");
            if(!checkAccessRights(clsUser::enUserPermissions::P_LIST_CLIENTS)) return;
            vector<clsBankClient> vClients =  clsBankClient::GetClientsList();
            string title = "Clients List Screen";
            string subTitle= "Clients (" + to_string(vClients.size()) + ")";
            _DrawScreenHeader(title, subTitle);
            cout << "   | " << left << setw(20) << "Account Number";
            cout << "   | " << left << setw(12) << "Client Name";
            cout << "   | " << left << setw(15) << "Phone";
            cout << "   | " << left << setw(25) << "Email";
            cout << "   | " << left << setw(10) << "PinCode";
            cout << "   | " << left << setw(15) << "Balance";
            cout << "   \n--------------------------------------------------------------------------------------------------\n";
            if(vClients.size() == 0){
                cout << "\n\t\t\t\tNo clients data in the list\n";
                cout << "   \n--------------------------------------------------------------------------------------------------\n";
                return;
            }

            for(clsBankClient &client: vClients){
                _printClientData(client);
                cout << endl;
            }
            cout << "   \n--------------------------------------------------------------------------------------------------\n";
        }   
};