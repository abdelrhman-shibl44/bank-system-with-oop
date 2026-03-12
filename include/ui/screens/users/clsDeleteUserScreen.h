#pragma once
using namespace std;
#include <iostream>
#include "inputValidate/clsInputValidate.h"
#include "../../../../include/models/clsUser.h"
#include "../../clsScreen.h"
#include "iomanip"
class clsDeleteUserScreen : protected clsScreen  {
        static void _printUserData(clsUser user){
        cout << "   | " << left << setw(10) <<  user.getUserName();
        cout << "   | " << left << setw(25) <<  user.getEmail();
        cout << "   | " << left << setw(15) <<  user.getPhone();
        cout << "   | " << left << setw(15) <<  user.getPassword();
        cout << "   | " << left << setw(15) <<  user.getPermissions() << endl;   
    }
    public: 
        static void DeleteUser(){
            _DrawScreenHeader("Delete User Screen");
            string accountNumber =  clsInputValidate::readString("\nEnter a an Account Number to delete? ");
            while(!clsUser::isUserExist(accountNumber)){
                cout << "User Already deleted or Not Exist Please Enter Another one: \n";
                accountNumber =  clsInputValidate::readString("Please Enter a New Account number? ");
            }
            clsUser User = clsUser::Find(accountNumber);
            _printUserData(User);
            char answer = clsInputValidate::readChar("Are you sure you want to delete this User? ");
            if(tolower(answer) == 'y'){
                if(User.Delete(accountNumber)){
                    cout << "User Deleted Successfully :) ";
                    _printUserData(User);
                }else{
                    cout << "Faild to delete User ): ";
                }
            }
        }
        
};