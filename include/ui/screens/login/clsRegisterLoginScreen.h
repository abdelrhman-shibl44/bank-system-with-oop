#pragma once
using namespace std;
#include <iostream>
#include "../../clsScreen.h"
#include "../../../../include/models/clsUser.h"
#include "utilities/clsUtil.h"
#include <iomanip>
class clsRegisterLoginScreen : protected clsScreen {
    static void _printUserData(clsUser::stLoginRegisterRecord user){
        cout << "   | " << left << setw(20) <<  user.DateTime;
        cout << "   | " << left << setw(12) <<  user.UserName;
        cout << "   | " << left << setw(15) <<  user.Password;
        cout << "   | " << left << setw(25) << to_string(user.Permissions) << endl;
    }
    
    public: 
        static void LoggedUsersInfo(){
            system("cls");
            if(!checkAccessRights(clsUser::enUserPermissions::P_LOGIN_LOGS)) return;
            vector<clsUser::stLoginRegisterRecord> vLoggedUser = clsUser::GetLoggedUserInfo();
            string title = "LoggedIn users List Screen";
            string subTitle= "LoggedIn users (" + to_string(vLoggedUser.size()) + ")";
            _DrawScreenHeader(title, subTitle);
            cout << "   | " << left << setw(20) << "Date&Time";
            cout << "   | " << left << setw(12) << "UserName";
            cout << "   | " << left << setw(15) << "Password";
            cout << "   | " << left << setw(25) << "Permissions";
            cout << "   \n--------------------------------------------------------------------------------------------------\n";
            
            if(vLoggedUser.size() == 0){
                cout << "\n\t\t\t\tNo LoggedIn users data in the list\n";
                cout << "   \n--------------------------------------------------------------------------------------------------\n";
                return;
            }

            for(clsUser::stLoginRegisterRecord &user: vLoggedUser){
                _printUserData(user);
                cout << endl;
            }
            cout << "   \n--------------------------------------------------------------------------------------------------\n";
        }   
};