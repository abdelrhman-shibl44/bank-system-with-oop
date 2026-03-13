#pragma once
using namespace std;
#include <iostream>
#include "inputValidate/clsInputValidate.h"
#include "../clsScreen.h"
#include "../../../include/models/clsBankClient.h"
#include <iomanip>
class clsClientInfoOptions : protected clsScreen {
    enum enInput {FirstName = 1, LastName, Email, Phone, PinCode, AccountBalance, All, Exist};
    static void _readClientInfo(enInput input,clsBankClient& client,short remainingFields){
        switch (input){
        case enInput::FirstName :
            client.setFirstName(clsInputValidate::readString("Enter First Name: "));     
            break;
        case enInput::LastName :
            client.setLastName(clsInputValidate::readString("Enter Last Name: "));
            break;
        case enInput::Email :
            client.setEmail(clsInputValidate::readString("Enter Email: "));
            break;
        case enInput::Phone :
            client.setPhone(clsInputValidate::readString("Enter Phone: "));
            break;
        case enInput::PinCode :
            client.setPinCode(clsInputValidate::readString("Enter PinCode: "));
            break;
        case enInput::AccountBalance :
            client.setAccountBalance(clsInputValidate::readNumber<double>("Enter Account Balance: "));
            break;
        case enInput::All :
                _readClientInfo(enInput::FirstName, client, remainingFields - 1);
                _readClientInfo(enInput::LastName, client, remainingFields - 1);
                _readClientInfo(enInput::Email, client, remainingFields - 1);
                _readClientInfo(enInput::Phone, client, remainingFields - 1);
                _readClientInfo(enInput::PinCode, client, remainingFields - 1);
                _readClientInfo(enInput::AccountBalance, client, remainingFields - 1);
                
            break;
        case enInput::Exist :
            break;
        default:
            cout << "Invalid Input \n";
            break;
        }
    }
    public:
        static void chooseWhatToUpdate(clsBankClient& client, bool add){
            int number;
            do{
                add ? number = 7 : number = clsInputValidate::readNumberBetween<int>(1,8,
                    "\nChoose a Field to Update\n\n"
                    "[1] FirstName        [2] LastName\n"
                    "[3] Email            [4] Phone\n"
                    "[5] PinCode          [6] Account Balance\n"
                    "[7] All          [8] Exit\n\n"
                    "Choose: ");
                _readClientInfo((enInput)number, client, number);
            }while(!add ? (enInput)number != enInput::Exist : false);
        }
};