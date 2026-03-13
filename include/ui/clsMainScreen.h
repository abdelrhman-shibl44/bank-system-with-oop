#pragma once
using namespace std;
#include <iostream>
#include "utilities/clsUtil.h"
#include "inputValidate/clsInputValidate.h"
#include "./clsScreen.h"
#include "./screens/clients/clsClientsListScreen.h"
#include "./screens/clients/clsAddClientScreen.h"
#include "./screens/clients/clsUpdateClientScreen.h"
#include "./screens/clients/clsDeleteClientScreen.h"
#include "./screens/clients/clsFindClientScreen.h"
#include "./screens/transactions/clsDepositScreen.h"
#include "./screens/transactions/clsWithdrawScreen.h"
#include "./screens/transactions/clsTransactionsScreen.h"
#include "./screens/transactions/clsTotalBalanceScreen.h"
#include "./screens/users/clsUpdateUserScreen.h"
#include "./screens/users/clsUsersScreen.h"
#include "./screens/login/clsLoginScreen.h"
#include "./screens/login/clsRegisterLoginScreen.h"
#include "./global.h"


class clsMainScreen : protected clsScreen {
    enum enOptions {SHOW = 1, ADD, DELETE, UPDATE, FIND, TRANSACTIONS, MANAGE_USERS,LOGIN_REGISTER, EXIST};
    static void _BackToMenu(){
        cout << "Press any key to go back to the Menu :)" << endl;
        system("pause>0");
        clsMainScreen::ShowMenuScreen();
    }

    static void ShowClientsListScreen(){
        clsClientsListScreen::ShowClientsList();
    }
    static void _AddNewClientScreen(){
        clsAddClientScreen::AddNewClient();
    }
    static void _FindClientScreen(){
        clsFindClientScreen::FindClient();
    }
    
    static void _DeleteClientScreen(){
        clsDeleteClientScreen::DeleteClient();
    }
    static void _UpdateClientScreen(){
        clsUpdateClientScreen::UpdateClient();
    }
    static void _ShowTransactionScreen(){
        clsTransactionsScreen::showTransactionMenu();
    }
    
    static void _ShowManageUsersMenu(){
        clsUsersScreen::showManageUsersMenu();
    }
    static void _ShowLoginRegisterScreen(){
        clsRegisterLoginScreen::LoggedUsersInfo();
    }
    static void _Logout(){
        currUser = clsUser::Find("", "");
        //it will go to main screen again;
    }

    static void _chooseFromMenu(short number){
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
            case enOptions::LOGIN_REGISTER :
                _ShowLoginRegisterScreen();
                _BackToMenu();
                break;
            case enOptions::EXIST: 
                system("cls");
                _Logout();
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
                    << clsUtil::Tabs(5) << "[8] Login Register.\n"
                    << clsUtil::Tabs(5) << "[9] Logout." << endl;
            cout << clsUtil::Tabs(5) <<"==================================================\n";
        short chosenOption = clsInputValidate::readNumberBetween<short>(1,9, "\t\t\t\t\tChoose what do you want to do? [1 to 9]? ");
        _chooseFromMenu(chosenOption);
    }
};