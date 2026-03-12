#pragma once
using namespace std;
#include <iostream>
#include "inputValidate/clsInputValidate.h"
#include "../clsScreen.h"
#include "../../../include/models/clsBankClient.h"
class clsDeleteClientScreen : protected clsScreen  {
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
        static void DeleteClient(){
            system("cls");
            if(!checkAccessRights(clsUser::enUserPermissions::P_DELETE_CLIENTS)) return;
            _DrawScreenHeader("Delete Client Screen");
            string accountNumber =  clsInputValidate::readString("\nEnter a an Account Number to delete? ");
            while(!clsBankClient::isClientExist(accountNumber)){
                cout << "Client Already deleted or Not Exist Please Enter Another one: \n";
                accountNumber =  clsInputValidate::readString("Please Enter a New Account number? ");
            }
            clsBankClient client = clsBankClient::Find(accountNumber);
            _print(client);
            char answer = clsInputValidate::readChar("Are you sure you want to delete this client? ");
            if(tolower(answer) == 'y'){
                if(client.Delete(accountNumber)){
                    cout << "Client Deleted Successfully :) ";
                    _print(client);
                }else{
                    cout << "Faild to delete client ): ";
                }
            }
        }
};