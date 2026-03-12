#pragma once
using namespace std;
#include <iostream>
#include "inputValidate/clsInputValidate.h"
#include "../../clsScreen.h"
#include "../../../../include/models/clsUser.h"
#include "./clsUserInfoOptions.h"
class clsAddUserScreen : protected clsScreen  {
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
        static void AddNewUser(){
            _DrawScreenHeader("Add New User");
            string userName =  clsInputValidate::readString("\nEnter a userName? ");
            while(clsUser::isUserExist(userName)){
                cout << "Client Already Exist Please Enter Another one: \n";
                userName =  clsInputValidate::readString("Please Enter a userName? ");
            }

            clsUser User = clsUser::_getAddUserObj(userName);
            clsUserInfoOptions::chooseWhatToUpdate(User, true);
            clsUser::enSaveResult result = User.Save();
            
            if(result == clsUser::enSaveResult::svSucceeded){
                _print(User);
                cout << "\nUser updated Successfully \n";
            }else{
                cout << "\nFaild to update file \n";
            }
        }
};