#pragma once
using namespace std;
#include <iostream>
#include "inputValidate/clsInputValidate.h"
#include "../clsScreen.h"
#include "../../../include/models/clsBankClient.h"
#include <iomanip>
class clsFindClientScreen : protected clsScreen  {
    static void _printClientData(clsBankClient client){
        cout << "   | " << left << setw(20) <<  client.getAccountNumber();
        cout << "   | " << left << setw(12) <<  client.getFirstName();
        cout << "   | " << left << setw(15) <<  client.getPhone();
        cout << "   | " << left << setw(25) <<  client.getEmail();
        cout << "   | " << left << setw(10) <<  client.getPinCode();
        cout << "   | " << left << setw(15) <<  client.getAccountBalance() << endl;   
    }
    public:
        static void FindClient(){
            system("cls");
            if(!checkAccessRights(clsUser::enUserPermissions::P_FIND_CLIENTS)) return;
            _DrawScreenHeader("Update Client Screen");
            string accountNumber =  clsInputValidate::readString("\nWhat Account Number You're looking for ? ");
            while(!clsBankClient::isClientExist(accountNumber)){
                cout << "Client Not Exist Please Enter Another one: \n";
                accountNumber =  clsInputValidate::readString("What Account Number You're looking for ? ");
            }
            clsBankClient client = clsBankClient::Find(accountNumber);
            if(client.isEmptyMode()){
                cout << "Client Not Found :( " << endl;
            }else{
                cout << "Client Found :) " << endl;
            }
            _printClientData(client);
        }
};