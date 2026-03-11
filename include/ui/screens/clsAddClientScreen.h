#pragma once
using namespace std;
#include <iostream>
#include "inputValidate/clsInputValidate.h"
#include "../clsScreen.h"
#include "../../../include/models/clsBankClient.h"
#include "./clsUserInfoOptions.h"
#include <iomanip>
class clsAddClientScreen : protected clsScreen  {
    enum enOptions {SHOW = 1, ADD, DELETE, UPDATE, FIND, TRANSACTIONS, MANAGE_USERS, EXIST};
    static void _printClientData(clsBankClient client){
        cout << "| " << left << setw(20) <<  client.getAccountNumber();
        cout << "| " << left << setw(12) <<  client.getFirstName();
        cout << "| " << left << setw(15) <<  client.getPhone();
        cout << "| " << left << setw(25) <<  client.getEmail();
        cout << "| " << left << setw(10) <<  client.getPinCode();
        cout << "| " << left << setw(15) <<  client.getAccountBalance() << endl;   
    }

    static void _print(clsBankClient client){
            cout << "\nClient Card:";
            cout << "\nFirstName    : " << client.getFirstName();
            cout << "\nLastName     : " << client.getLastName();
            cout << "\nFullName     : " << client.getFullName();
            cout << "\nEmail        : " << client.getEmail();
            cout << "\nPhone        : " << client.getPhone();
            cout << "\nAccount Number : " << client.getAccountNumber();
            cout << "\nPassword     : " << client.getPinCode();
            cout << "\nBalance      : " << client.getAccountBalance();
            cout <<"\n___________________________________________\n";
    }
    
    public: 
        static void AddNewClient(){
            _DrawScreenHeader("Add New Client Screen");
            string accountNumber =  clsInputValidate::readString("\nEnter a new Account Number? ");
            while(clsBankClient::isClientExist(accountNumber)){
                cout << "Client Already Exist Please Enter Another one: \n";
                accountNumber =  clsInputValidate::readString("Please Enter a New Account number? ");
            }

            clsBankClient client = clsBankClient::_getAddClientObj(accountNumber);
            clsUserInfoOptions::chooseWhatToUpdate(client, true);
            clsBankClient::enSaveResult result = client.Save();
            
            if(result == clsBankClient::enSaveResult::svSucceeded){
                _print(client);
                cout << "\nClient updated Successfully \n";
            }else{
                cout << "\nFaild to update file \n";
            }
        }
};