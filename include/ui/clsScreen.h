#pragma once
using namespace std;
#include <iostream>
#include "utilities/clsUtil.h"
#include "../../include/models/clsUser.h"
#include "./global.h"
#include "datelib/clsDate.h"
class clsScreen{
    protected:
        static void _DrawScreenHeader(string title, string subTitle = ""){
            cout << clsUtil::Tabs(5) << "__________________________________________________\n\n";
            cout << clsUtil::Tabs(7) << title << endl;
            subTitle.length() > 0 && cout << clsUtil::Tabs(7) << subTitle << endl;
            cout << clsUtil::Tabs(5) << "__________________________________________________\n\n";
            cout << clsUtil::Tabs(5) << "User: " << currUser.getUserName() << endl;
            cout << clsUtil::Tabs(5) << "Date: " << clsDate::getCurrDate().dateToString() << "\n\n";
        }
        static bool checkAccessRights(clsUser::enUserPermissions permissions){
            if(!currUser.checkAccessRights(permissions)){
                cout << clsUtil::Tabs(5) <<"====================================================\n";
                cout << clsUtil::Tabs(5) <<"====================Access Denied====================\n";
                cout << clsUtil::Tabs(5) <<"================ Contact Your Admin ===================\n";
                cout << clsUtil::Tabs(5) <<"====================================================\n";
                return false;
            }else{
                return true;
            }
        }
};