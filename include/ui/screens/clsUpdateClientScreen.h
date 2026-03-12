#pragma once
using namespace std;
#include <iostream>
#include "inputValidate/clsInputValidate.h"
#include "../clsScreen.h"
#include "../../../include/models/clsBankClient.h"
#include "./clsClientInfoOptions.h"
class clsUpdateClientScreen : protected clsScreen  {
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
        static void UpdateClient(){
            system("cls");
            if(!checkAccessRights(clsUser::enUserPermissions::P_UPDATE_CLIENTS)) return;
            _DrawScreenHeader("Update Client Screen");
            string accountNumber =  clsInputValidate::readString("\nPlease Enter the Account number you want to update? ");
            while(!clsBankClient::isClientExist(accountNumber)){
                cout << "Client Not Exist Please Enter Another one: \n";
                accountNumber =  clsInputValidate::readString("Please Enter the Account number you want to update? ");
            }
            clsBankClient client = clsBankClient::Find(accountNumber);
            _print(client);
            clsClientInfoOptions::chooseWhatToUpdate(client, false);

            if(client.Save() == clsBankClient::enSaveResult::svSucceeded){
                _print(client);
                cout << "\nClient updated Successfully \n";
            }else{
                cout << "\nFaild to update file \n";
            }

        }
};  