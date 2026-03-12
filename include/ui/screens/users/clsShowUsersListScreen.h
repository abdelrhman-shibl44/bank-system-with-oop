#pragma once
using namespace std;
#include <iostream>
#include "inputValidate/clsInputValidate.h"
#include "../../../../include/models/clsBankClient.h"
#include "../../clsScreen.h"
#include "iomanip"
class clsShowUsersListScreen : protected clsScreen  {
    static void _printUserData(clsUser user){
        cout << "   | " << left << setw(10) <<  user.getUserName();
        cout << "   | " << left << setw(25) <<  user.getEmail();
        cout << "   | " << left << setw(15) <<  user.getPhone();
        cout << "   | " << left << setw(15) <<  user.getPassword();
        cout << "   | " << left << setw(15) <<  user.getPermissions() << endl;   
    }
    
    public: 
        static void ShowClientsList(){
            system("cls");
            vector<clsUser> vUsers =  clsUser::GetUsersList() ;
            string title = "Users List Screen";
            string subTitle= "Users (" + to_string(vUsers.size()) + ")";
            _DrawScreenHeader(title, subTitle);
            cout << "   | " << left << setw(10) << "User Name";
            cout << "   | " << left << setw(25) << "Email";
            cout << "   | " << left << setw(15) << "Phone";
            cout << "   | " << left << setw(15) << "Password";
            cout << "   | " << left << setw(15) << "Permissions";
            cout << "   \n--------------------------------------------------------------------------------------------------\n";
            if(vUsers.size() == 0){
                cout << "\n\t\t\t\tNo clients data in the list\n";
                cout << "   \n--------------------------------------------------------------------------------------------------\n";
                return;
            }

            for(clsUser &user: vUsers){
                _printUserData(user);
                cout << endl;
            }
            cout << "   \n--------------------------------------------------------------------------------------------------\n";
        }
};
            
