#pragma once
using namespace std;
#include <iostream>
#include "utilities/clsUtil.h"
#include "inputValidate/clsInputValidate.h"
#include "../clsScreen.h"
#include "./clsTransactionsScreen.h"
#include "./users/clsShowUsersListScreen.h"
#include "./users/clsAddUserScreen.h"
#include "./users/clsUpdateUserScreen.h"
#include "./users/clsDeleteUserScreen.h"
#include "./users/clsFindUserScreen.h"

class clsUsersScreen : protected clsScreen {
    enum enTransactions {DEPOSIT = 1, WITHDRAW, TOTALBALANCE, MAINMENU};
    enum enUsersOptions {SHOW_USER = 1, ADD_USER, UPDATE_USER,DELETE_USER, FIND_USER, USERS_EXIST};

    static void _ShowUserListScreen(){
        clsShowUsersListScreen::ShowClientsList();
    }
    static void _AddNewUserScreen(){
        clsAddUserScreen::AddNewUser();
    }
    static void _FindUserScreen(){
        clsFindUserScreen::FindUser();
    }
    static void _DeleteUserScreen(){
        clsDeleteUserScreen::DeleteUser();
    }
    static void _UpdateUserScreen(){
        clsUpdateUserScreen::UpdateUser();
    }

    static void _backToUsersMenue(){
        cout << "Press any key to go back to the user Menu :)" << endl;
        system("pause>0");
        showManageUsersMenu();
    }

    static void _usersMenue(short number){
        switch ((enUsersOptions) number){
            case enUsersOptions::SHOW_USER:
                _ShowUserListScreen();
                _backToUsersMenue();
                break;  
            case enUsersOptions::ADD_USER:
                _AddNewUserScreen();
                _backToUsersMenue();
                break;
            case enUsersOptions::FIND_USER:
                _FindUserScreen();
                _backToUsersMenue();
                break;
            case enUsersOptions::DELETE_USER:
                _DeleteUserScreen();
                _backToUsersMenue();
                break;
            case enUsersOptions::UPDATE_USER:
                _UpdateUserScreen();
                _backToUsersMenue();
                break;
            case enUsersOptions::USERS_EXIST :
            {
                //do nothing
            }
            default:
                cout << "Invalid Screen" << endl;
                break;
        }
    };
        
        public:
            static void showManageUsersMenu(){
                system("cls");
                _DrawScreenHeader("Manage Users Screen");
                if(!checkAccessRights(clsUser::enUserPermissions::P_MANAGE_USERS)) return;
                cout << clsUtil::Tabs(5) <<"==================================================\n";
                cout << clsUtil::Tabs(5) << "\t\tUsers Menu Screen\n";
                cout << clsUtil::Tabs(5) <<"==================================================\n";
                cout << clsUtil::Tabs(5) << "[1] Users List.\n";
                cout << clsUtil::Tabs(5) << "[2] Add New User.\n";
                cout << clsUtil::Tabs(5) << "[3] Update User Info.\n";
                cout << clsUtil::Tabs(5) << "[4] Delete User.\n";
                cout << clsUtil::Tabs(5) << "[5] Find User.\n";
                cout << clsUtil::Tabs(5) << "[6] Main Menu." << endl;
                cout << clsUtil::Tabs(5) <<"==================================================\n";
                short chosenOption = clsInputValidate::readIntNumberBetween(1,6,"\t\t\t\t\tChoose what do you want to do? [1 to 6]?");
                _usersMenue(chosenOption);
            }
};