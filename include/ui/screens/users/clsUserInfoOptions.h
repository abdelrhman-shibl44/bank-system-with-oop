#pragma once
using namespace std;
#include <iostream>
#include "inputValidate/clsInputValidate.h"
#include "../../clsScreen.h"
#include "../../../../include/models/clsUser.h"
#include <iomanip>
class clsUserInfoOptions : protected clsScreen {
    enum enInput {FirstName = 1, LastName, Email, Phone, Password, Permissions , All, Exist};
    static void _readUserInfo(enInput input,clsUser& User,short remainingFields){
        switch (input){
        case enInput::FirstName :
            User.setFirstName(clsInputValidate::readString("Enter First Name: "));     
            break;
        case enInput::LastName :
            User.setLastName(clsInputValidate::readString("Enter Last Name: "));
            break;
        case enInput::Email :
            User.setEmail(clsInputValidate::readString("Enter Email: "));
            break;
        case enInput::Phone :
            User.setPhone(clsInputValidate::readString("Enter Phone: "));
            break;
        case enInput::Password :
            User.setPassword(clsInputValidate::readString("Enter Password: "));
            break;
        case enInput::Permissions :
            User.setPermissions(clsInputValidate::readIntNumber("Enter Permissions: "));
            break;
        case enInput::All :
                _readUserInfo(enInput::FirstName, User, remainingFields - 1);
                _readUserInfo(enInput::LastName, User, remainingFields - 1);
                _readUserInfo(enInput::Email, User, remainingFields - 1);
                _readUserInfo(enInput::Phone, User, remainingFields - 1);
                _readUserInfo(enInput::Password, User, remainingFields - 1);
                _readUserInfo(enInput::Permissions, User, remainingFields - 1);
                
            break;
        case enInput::Exist :
            break;
        default:
            cout << "Invalid Input \n";
            break;
        }
    }
    public:
        static void chooseWhatToUpdate(clsUser& user, bool add){
            int number;
            do{
                add ? number = 7 : number = clsInputValidate::readDblNumberBetween(1,8,
                    "\nChoose a Field to Update\n\n"
                    "[1] FirstName        [2] LastName\n"
                    "[3] Email            [4] Phone\n"
                    "[5] Password         [6] Permissions\n"
                    "[7] All              [8] Exit\n\n"
                    "Choose: ");
                _readUserInfo((enInput)number, user, number);
            }while(!add ? (enInput)number != enInput::Exist : false);
        }
};