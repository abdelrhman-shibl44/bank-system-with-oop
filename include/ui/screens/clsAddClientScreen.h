#pragma once
using namespace std;
#include <iostream>
#include "inputValidate/clsInputValidate.h"
#include "../clsScreen.h"
#include "../../../include/models/clsBankClient.h"
#include "./clsClientInfoOptions.h"
#include <iomanip>
class clsAddClientScreen : protected clsScreen  {
    enum enOptions {SHOW = 1, ADD, DELETE, UPDATE, FIND, TRANSACTIONS, MANAGE_USERS, EXIST};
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
            system("cls");
            if(!checkAccessRights(clsUser::enUserPermissions::P_ADD_CLIENTS)) return;
            _DrawScreenHeader("Add New Client Screen");
            string accountNumber =  clsInputValidate::readString("\nEnter a new Account Number? ");
            while(clsBankClient::isClientExist(accountNumber)){
                cout << "Client Already Exist Please Enter Another one: \n";
                accountNumber =  clsInputValidate::readString("Please Enter a New Account number? ");
            }

            clsBankClient client = clsBankClient::_getAddClientObj(accountNumber);
            clsClientInfoOptions::chooseWhatToUpdate(client, true);
            clsBankClient::enSaveResult result = client.Save();
            
            if(result == clsBankClient::enSaveResult::svSucceeded){
                _print(client);
                cout << "\nClient updated Successfully \n";
            }else{
                cout << "\nFaild to update file \n";
            }
        }
};