#pragma once
using namespace std;
#include <iostream>
#include "inputValidate/clsInputValidate.h"
#include "../../../../include/models/clsUser.h"
#include "../../clsScreen.h"
#include <iomanip>
class clsFindUserScreen : protected clsScreen  {
    static void _printUserData(clsUser user){
        cout << "   | " << left << setw(10) <<  user.getUserName();
        cout << "   | " << left << setw(25) <<  user.getEmail();
        cout << "   | " << left << setw(15) <<  user.getPhone();
        cout << "   | " << left << setw(15) <<  user.getPassword();
        cout << "   | " << left << setw(15) <<  user.getPermissions() << endl;
    }
    public: 
        static void FindUser(){
            _DrawScreenHeader("Find User Screen");
            string username =  clsInputValidate::readString("\nWhat UserName You're looking for ? ");
            while(!clsUser::isUserExist(username)){
                cout << "User Not Exist Please Enter Another one: \n";
                username =  clsInputValidate::readString("What UserName You're looking for ? ");
            }
            clsUser User = clsUser::Find(username);
            if(User.isEmptyMode()){
                cout << "User Not Found :( " << endl;
            }else{
                cout << "User Found :) " << endl;
            }
            _printUserData(User);
        }
};