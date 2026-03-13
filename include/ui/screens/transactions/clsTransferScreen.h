#pragma once
using namespace std;
#include <iostream>
#include "inputValidate/clsInputValidate.h"
#include "../../clsScreen.h"
#include "../../../../include/models/clsBankClient.h"
#include <iomanip>
class clsTransferScreen : protected clsScreen  {
    static void _printClientData(clsBankClient client){
        cout << "   | " << left << setw(20) <<  client.getAccountNumber();
        cout << "   | " << left << setw(12) <<  client.getFirstName();
        cout << "   | " << left << setw(15) <<  client.getPhone();
        cout << "   | " << left << setw(25) <<  client.getEmail();
        cout << "   | " << left << setw(10) <<  client.getPinCode();
        cout << "   | " << left << setw(15) <<  client.getAccountBalance() << endl;   
    }
    
    public: 
        static void TransferScreen(){
            _DrawScreenHeader("Transfer Screen");   

            string accountNumber1 =  clsInputValidate::readString("\nPlease Enter the Account number you want to Transfer from? ");
            while(!clsBankClient::isClientExist(accountNumber1)){
                cout << "Client Not Exist Please Enter Another one: \n";
                accountNumber1 =  clsInputValidate::readString("Please Enter the Account number you want to Transfer from? ");
            }

            clsBankClient client1 = clsBankClient::Find(accountNumber1);
            _printClientData(client1);

            string accountNumber2 =  clsInputValidate::readString("\nPlease Enter the Account number you want to Transfer to? ");
            while(!clsBankClient::isClientExist(accountNumber2)){
                cout << "Client Not Exist Please Enter Another one: \n";
                accountNumber2 =  clsInputValidate::readString("Please Enter the Account number you want to Transfer to? ");
            }

            clsBankClient client2 = clsBankClient::Find(accountNumber2);
            _printClientData(client2);

            double transferAmount = clsInputValidate::readNumber<double>("Please Enter Transfer Amount ?");
            char answer = clsInputValidate::readChar("Are you sure you want to make this transaction y/n ?");

            if(tolower(answer) == 'y'){
                if(!client1.Transfer(transferAmount, client2)){
                    cout << "Faild, the amount you entered larger than the Account Balance \n";
                    cout << "Transfer Amount: " << transferAmount << endl;
                    cout << "Your Balance is " << client1.getAccountBalance() << endl;
                    return;
                };
                cout << "Transfer made Successfully :)\n";
            }else{
                cout << "\n Operation was Cancelled" << endl;
            }
                cout << "\n--------------------------------------------\n";
            _printClientData(client1);
            cout << "\n--------------------------------------------\n";
            _printClientData(client2);
        }
};