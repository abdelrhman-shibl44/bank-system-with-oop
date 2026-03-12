#pragma once
using namespace std;
#include <iostream>
#include "inputValidate/clsInputValidate.h"
#include "../../clsScreen.h"
#include "../../../../include/models/clsUser.h"
#include "./clsUserInfoOptions.h"
class clsUpdateUserScreen : protected clsScreen  {
    static void _print(clsUser user){
            cout << "\n User Card:";
            cout << "\nFirstName    : " << user.getFirstName();
            cout << "\nLastName     : " << user.getLastName();
            cout << "\nFullName     : " << user.getFullName();
            cout << "\nEmail        : " << user.getEmail();
            cout << "\nPhone        : " << user.getPhone();
            cout << "\nUserName     : " << user.getUserName();
            cout << "\nPassword     : " << user.getPassword();
            cout << "\nPermissions  : " << user.getPermissions();
            cout <<"\n___________________________________________\n";
    }
    public: 
        static void UpdateUser(){
            _DrawScreenHeader("Update User Screen");
            string username =  clsInputValidate::readString("\nPlease Enter the userName you want to update? ");
            while(!clsUser::isUserExist(username)){
                cout << "User Not Exist Please Enter Another one: \n";
                username =  clsInputValidate::readString("Please Enter the userName you want to update? ");
            }
            clsUser User = clsUser::Find(username);
            _print(User);
            clsUserInfoOptions::chooseWhatToUpdate(User, false);

            if(User.Save() == clsUser::enSaveResult::svSucceeded){
                _print(User);
                cout << "\nUser updated Successfully \n";
            }else{
                cout << "\nFaild to update file \n";
            }

        }
};