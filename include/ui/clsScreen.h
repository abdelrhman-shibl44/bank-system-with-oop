#pragma once
using namespace std;
#include <iostream>
#include "utilities/clsUtil.h"
class clsScreen{
    protected:
        static void _DrawScreenHeader(string title, string subTitle = ""){
            cout << clsUtil::Tabs(5) << "__________________________________________________\n\n";
            cout << clsUtil::Tabs(7) << "   " << title << endl;
            subTitle.length() > 0 && cout << "\n" << clsUtil::Tabs(5) << subTitle << endl;
            cout << clsUtil::Tabs(5) << "__________________________________________________\n\n";
        }
};