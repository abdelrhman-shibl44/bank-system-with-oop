#pragma once
using namespace std;
#include <iostream>
#include "utilities/clsUtil.h"
#include "inputValidate/clsInputValidate.h"
#include "./clsScreen.h"
class clsMainScreen : protected clsScreen {
    enum enOptions {SHOW = 1, ADD, DELETE, UPDATE, FIND, TRANSACTIONS, MANAGE_USERS, EXIST};
    static void _BackToMenu(){
        cout << "Press any key to go back to the Menu :)" << endl;
        system("pause>0");
        clsMainScreen::ShowMenuScreen();
    }
    static void ShowClientsListScreen(){
        cout << "will implement client list \n";
    }
    static void _AddNewClientScreen(){
        cout << "will implement add new client \n";
    }
    static void _FindClientScreen(){
        cout << "will implement find client \n";
    }

    static void _DeleteClientScreen(){
        cout << "will implement delete client \n";
    }
    static void _UpdateClientScreen(){
        cout << "will implement update client \n";
    }
    static void _ShowTransactionScreen(){
        cout << "will implement transations \n";
    }

    static void _ShowManageUsersMenu(){
        cout << "will implement User manage menu \n";
    }
    static void _ShowLoginScreen(){
        cout << "will implement Login Screen \n";
    }

    static short _chooseFromMenu(short number){
        switch ((enOptions) number){
            case enOptions::SHOW: 
                ShowClientsListScreen();
                _BackToMenu();
                break;  
            case enOptions::ADD:
                _AddNewClientScreen();
                _BackToMenu();
                break;
            case enOptions::FIND:
                _FindClientScreen();
                _BackToMenu();
                break;
            case enOptions::DELETE:
                _DeleteClientScreen();
                _BackToMenu();
                break;
            case enOptions::UPDATE:
                _UpdateClientScreen();
                _BackToMenu();
                break;
            case enOptions::TRANSACTIONS:
                _ShowTransactionScreen();
                _BackToMenu();
                break;
            case enOptions::MANAGE_USERS :
                _ShowManageUsersMenu();
                _BackToMenu();
                break;
            case enOptions::EXIST: 
                _ShowLoginScreen();
                break;
                default:
                break;
            }
        }

        
        
        public:
        static void ShowMenuScreen(){
            system("cls");
            _DrawScreenHeader("Main Menu");
            cout << clsUtil::Tabs(5) <<"==================================================\n";
            cout << clsUtil::Tabs(7) <<  "Main Menu Screen\n";
            cout << clsUtil::Tabs(5) <<"==================================================\n";
            cout << clsUtil::Tabs(5) << "[1] Show Client List.\n"
            << clsUtil::Tabs(5) << "[2] Add New Client.\n"
            << clsUtil::Tabs(5) << "[3] Delete Client.\n"
            << clsUtil::Tabs(5) << "[4] Update Client Info.\n"
            << clsUtil::Tabs(5) << "[5] Find Client.\n"
            << clsUtil::Tabs(5) << "[6] Transactions.\n"
            << clsUtil::Tabs(5) << "[7] Manage Users.\n"
            << clsUtil::Tabs(5) << "[8] Logout." << endl;
            cout << clsUtil::Tabs(5) <<"==================================================\n";
        short chosenOption = clsInputValidate::readDblNumberBetween(1,8, "\t\t\t\t\tChoose what do you want to do? [1 to 8]? ");
        _chooseFromMenu(chosenOption);
    }
};