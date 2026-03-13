#pragma once
using namespace std;
#include <iostream>
#include "inputValidate/clsInputValidate.h"
#include "../../clsScreen.h"
#include "../../../../include/models/clsBankClient.h"
class clsWithDrawScreen : protected clsScreen  {
    static void _printClientData(clsBankClient client){
        cout << "   | " << left << setw(20) <<  client.getAccountNumber();
        cout << "   | " << left << setw(12) <<  client.getFirstName();
        cout << "   | " << left << setw(15) <<  client.getPhone();
        cout << "   | " << left << setw(25) <<  client.getEmail();
        cout << "   | " << left << setw(10) <<  client.getPinCode();
        cout << "   | " << left << setw(15) <<  client.getAccountBalance() << endl;   
    }
    
    public: 
        static void Withdraw(){
            _DrawScreenHeader("Withdraw Screen");   

            string accountNumber =  clsInputValidate::readString("\nPlease Enter the Account number you want to Withdraw from? ");
            while(!clsBankClient::isClientExist(accountNumber)){
                cout << "Client Not Exist Please Enter Another one: \n";
                accountNumber =  clsInputValidate::readString("Please Enter the Account number you want to Withdraw from? ");
            }
            clsBankClient client = clsBankClient::Find(accountNumber);
            _printClientData(client);
            double withdrawAmount = clsInputValidate::readNumber<double>("Please Enter Withdraw Amount ?");
            char answer = clsInputValidate::readChar("Are you sure you want to make this transaction y/n ?");
            if(tolower(answer) == 'y'){
                if(!client.WithDraw(withdrawAmount)){
                    cout << "Faild, the amount you entered larger than the Account Balance \n";
                    cout << "Withdraw Amount: " << withdrawAmount << endl;
                    cout << "Your Balance is " << client.getAccountBalance() << endl;
                }else{
                    cout << "Withdraw made Successfully :)\n";
                    cout << "Your new Balance is " << client.getAccountBalance() << endl;
                };
            }else{
                cout << "\n Operation was Cancelled" << endl;
            }
        }
};