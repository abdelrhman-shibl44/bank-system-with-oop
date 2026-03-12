#pragma once
using namespace std;
#include <iostream>
#include "../../clsScreen.h"
#include "../../../../include/models/clsBankClient.h"
class clsTotalBalanceScreen : protected clsScreen  {
    public: 
    void ShowTotalBalances(){
        _DrawScreenHeader("Total Balance Screen");
        double Balances = clsBankClient::GetTotalBalance();
        cout << clsUtil::Tabs(4) << " total Balances is " << Balances << "\n";
        Balances > 0 && cout << clsUtil::Tabs(5) << "(" << clsUtil::convertNumToText(Balances) << ")" << endl;
    }
};