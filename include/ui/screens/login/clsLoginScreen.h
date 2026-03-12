#pragma once
using namespace std;
#include <iostream>
#include "inputValidate/clsInputValidate.h"
#include "../../clsScreen.h"
#include "../../../../include/models/clsUser.h"
#include "../../clsMainScreen.h"
#include "../../global.h"
#include <iomanip>
class clsLoginScreen : protected clsScreen  {
    static void _Login(){
        bool userExist = false;
            do{
                string username = clsInputValidate::readString("Enter Username? ");
                string password = clsInputValidate::readString("Enter Password? ");
                currUser =  clsUser::Find(username, password);
                userExist = !currUser.isEmptyMode();
                if(!userExist){
                    cout << "Invalid Credentials!" << endl;
                }
            }while(!userExist);
    }
    public: 
        static void Login(){
            system("cls");
            _DrawScreenHeader("Login Screen");
            _Login();
            clsMainScreen::ShowMenuScreen();
        }
};