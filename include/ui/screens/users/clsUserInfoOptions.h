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
            User.setPermissions(_setUserPermissions());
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

    static int _addNewPermission(char answer,int &permissions, int perm){
            if(tolower(answer) == 'y'){
                permissions += perm;
            }
            return permissions;
        }
        
    static int _setUserPermissions(){
            char answer = 'y';
            int permissions = 0;

            answer = clsInputValidate::readChar("Do you want to give this User all permissions Y/N? ");
            if(tolower(answer) == 'y'){
                permissions = -1;
                return permissions;
            }

            cout << "\nDo you want to give access to: \n ";
            answer = clsInputValidate::readChar("\n Show Client List y/n? ");
                _addNewPermission(answer, permissions, clsUser::enUserPermissions::P_LIST_CLIENTS);
            answer = clsInputValidate::readChar("\n Add new Client y/n? ");
                _addNewPermission(answer, permissions, clsUser::enUserPermissions::P_ADD_CLIENTS);
            answer = clsInputValidate::readChar("\n Delete Client y/n? ");
                _addNewPermission(answer, permissions, clsUser::enUserPermissions::P_DELETE_CLIENTS);
            answer = clsInputValidate::readChar("\n Update Client y/n? ");
                _addNewPermission(answer, permissions, clsUser::enUserPermissions::P_UPDATE_CLIENTS);
            answer = clsInputValidate::readChar("\n Find Client y/n? ");
                _addNewPermission(answer, permissions, clsUser::enUserPermissions::P_FIND_CLIENTS);
            answer = clsInputValidate::readChar("\n Transactions y/n? ");
                _addNewPermission(answer, permissions, clsUser::enUserPermissions::P_TRANSACTIONS);
            answer = clsInputValidate::readChar("\n Manage Users y/n? ");
                _addNewPermission(answer, permissions, clsUser::enUserPermissions::P_MANAGE_USERS);
            answer = clsInputValidate::readChar("\n Login Logs y/n? ");
                _addNewPermission(answer, permissions, clsUser::enUserPermissions::P_LOGIN_LOGS);
            answer = clsInputValidate::readChar("\n Transfer Logs y/n? ");
                _addNewPermission(answer, permissions, clsUser::enUserPermissions::P_TRANSFER_LOGS);
            return permissions;
        }
    public:
        static void chooseWhatToUpdate(clsUser& user, bool add){
            int number;
            do{
                add ? number = 7 : number = clsInputValidate::readNumberBetween<int>(1,8,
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