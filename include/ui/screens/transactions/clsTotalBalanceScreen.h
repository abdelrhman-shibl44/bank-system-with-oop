#pragma once
using namespace std;
#include <iostream>
#include "../../clsScreen.h"
#include "../../../../include/models/clsBankClient.h"
#include "../clients/clsClientsListScreen.h"
class clsTotalBalanceScreen : protected clsScreen  {
    public: 
    static void ShowTotalBalances(){
        _DrawScreenHeader("Total Balance Screen");
        clsClientsListScreen::ShowClientsList();
        double Balances = clsBankClient::GetTotalBalance();
        cout << clsUtil::Tabs(4) << " total Balances is " << Balances << "\n";
        Balances > 0 && cout << clsUtil::Tabs(5) << "(" << clsUtil::convertNumToText(Balances) << ")" << endl;
    }
};