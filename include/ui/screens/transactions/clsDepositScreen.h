#pragma once
using namespace std;
#include <iostream>
#include "inputValidate/clsInputValidate.h"
#include "../../clsScreen.h"
#include "../../../../include/models/clsBankClient.h"
class clsDepositScreen : protected clsScreen  {
    static void _printClientData(clsBankClient client){
        cout << "   | " << left << setw(20) <<  client.getAccountNumber();
        cout << "   | " << left << setw(12) <<  client.getFirstName();
        cout << "   | " << left << setw(15) <<  client.getPhone();
        cout << "   | " << left << setw(25) <<  client.getEmail();
        cout << "   | " << left << setw(10) <<  client.getPinCode();
        cout << "   | " << left << setw(15) <<  client.getAccountBalance() << endl;   
    }
    
    public: 
        static void Deposit(){
            _DrawScreenHeader("Deposit Screen");   

            string accountNumber =  clsInputValidate::readString("\nPlease Enter the Account number you want to Deposit for? ");
            while(!clsBankClient::isClientExist(accountNumber)){
                cout << "Client Not Exist Please Enter Another one: \n";
                accountNumber =  clsInputValidate::readString("Please Enter the Account number you want to Deposit for? ");
            }
            clsBankClient client = clsBankClient::Find(accountNumber);
            _printClientData(client);
            double depositAmount = clsInputValidate::readNumber<double>("Please Enter Deposit Amount ?");
            char answer = clsInputValidate::readChar("Are you sure you want to make this transaction y/n ?");
            if(tolower(answer) == 'y'){
                client.Deposit(depositAmount);
            }else{
                cout << "\n Operation was Cancelled" << endl;
            }
        }
};