#pragma once
using namespace std;
#include <iostream>
#include "inputValidate/clsInputValidate.h"
#include "../../clsScreen.h"
#include "../../../../include/models/clsUser.h"
#include "../../clsMainScreen.h"
#include "../../global.h"
#include <iomanip>
#include <fstream>
class clsLoginScreen : protected clsScreen  {
    static void _Login(){
        bool userExist = false;
        FaildTrials = 0;
            do{
                if(FaildTrials == 3) return;
                string username = clsInputValidate::readString("Enter Username? ");
                string password = clsInputValidate::readString("Enter Password? ");
                currUser =  clsUser::Find(username, password);
                userExist = !currUser.isEmptyMode();
                if(!userExist){
                    FaildTrials++;
                    cout << "Invalid Credentials!" << endl;
                    cout << "FaildTrials are" +  to_string(FaildTrials) << endl;
                    printf("you have %d trials to login\n", 3 - FaildTrials);
                }
            }while(!userExist);
            currUser._RegisterLoginLog();
            clsMainScreen::ShowMenuScreen();
    }
    public: 
        static void Login(){
            system("cls");
            _DrawScreenHeader("Login Screen");
            _Login();
        }
};