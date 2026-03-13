#pragma once
using namespace std;
#include <iostream>
#include "utilities/clsUtil.h"
#include "inputValidate/clsInputValidate.h"
#include "../clsScreen.h"
#include "../clsMainScreen.h"
#include "./transactions/clsDepositScreen.h"
#include "./transactions/clsWithdrawScreen.h"
#include "./transactions/clsTotalBalanceScreen.h"
#include "./transactions/clsTransferScreen.h"
#include "./transactions/clsTransferLogScreen.h"
class clsTransactionsScreen : protected clsScreen {
    enum enTransactions {DEPOSIT = 1, WITHDRAW, TOTALBALANCE, TRANSFER, TRANSFERLOG, MAINMENU};

    static void _ShowDepositScreen(){
        clsDepositScreen::Deposit();
    }
    static void _ShowWithdrawScreen(){
        clsWithDrawScreen::Withdraw();
    }
    static void _ShowTotalBalancesScreen(){
        clsTotalBalanceScreen::ShowTotalBalances();
    }
    static void _ShowTransferScreen(){
        clsTransferScreen::TransferScreen();
    }
    static void _ShowTransferLogScreen(){
        clsTransferLogScreen::ShowTransferLog();
    }
    
    static void _BackToTransactionMenu(){
        cout << "Press any key to go back to the transaction menu :)" << endl;
        system("pause>0");
        showTransactionMenu();
    }

    static void _chooseTransaction(short number){
    switch ((enTransactions) number){
        case enTransactions::DEPOSIT :
            system("cls");
            _ShowDepositScreen();
            _BackToTransactionMenu();
            break;
            case enTransactions::WITHDRAW :
            system("cls");
            _ShowWithdrawScreen();
            _BackToTransactionMenu();
            break;
            case enTransactions::TOTALBALANCE :
            system("cls");
            _ShowTotalBalancesScreen();
            _BackToTransactionMenu();
            break;
            case enTransactions::TRANSFER :
            system("cls");
            _ShowTransferScreen();
            _BackToTransactionMenu();
            break;
            case enTransactions::TRANSFERLOG :
            system("cls");
            _ShowTransferLogScreen();
            _BackToTransactionMenu();
            break;
            case enTransactions::MAINMENU :
                //will direct to main menu screen;
            break;
        default:
            cout << "Invalid Screen!" << endl;
            break;
    }
}
        
        public:
            static void showTransactionMenu(){
            system("cls");
            _DrawScreenHeader("Transactions Screen");
            if(!checkAccessRights(clsUser::enUserPermissions::P_TRANSACTIONS)) return;
            cout << clsUtil::Tabs(5) <<"==================================================\n";
            cout << clsUtil::Tabs(5) << "\t\tTransactions Menu Screen\n";
            cout << clsUtil::Tabs(5) <<"==================================================\n";
            cout << clsUtil::Tabs(5) << "\t[1] Deposit.\n";
            cout << clsUtil::Tabs(5) << "\t[2] Withdraw.\n";
            cout << clsUtil::Tabs(5) << "\t[3] Total Balances.\n";
            cout << clsUtil::Tabs(5) << "\t[4] Transfer.\n";
            cout << clsUtil::Tabs(5) << "\t[5] Transfer Log.\n";
            cout << clsUtil::Tabs(5) << "\t[6] Main Menu.\n";
            cout << clsUtil::Tabs(5) <<"==================================================\n";
            short chosenOption = clsInputValidate::readNumberBetween<short>(1,6, "Choose what do you want to do? [1 to 6]?");
            _chooseTransaction(chosenOption);
    }
};