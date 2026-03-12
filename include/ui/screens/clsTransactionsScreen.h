#pragma once
using namespace std;
#include <iostream>
#include "utilities/clsUtil.h"
#include "inputValidate/clsInputValidate.h"
#include "../clsScreen.h"
#include "../clsMainScreen.h"
class clsTransactionsScreen : protected clsScreen {
    enum enTransactions {DEPOSIT = 1, WITHDRAW, TOTALBALANCE, MAINMENU};

    static void _ShowDepositScreen(){
        cout << "depositScreen Will be here" << endl;
    }
    static void _ShowWithdrawScreen(){
        cout << "withdrawScreen Will be here" << endl;
    }
    static void _ShowTotalBalancesScreen(){
        cout << "TotalBalance Will be here" << endl;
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
            _DrawScreenHeader("Transactions Screen");
            system("cls");
            cout <<"==================================================\n";
            cout << "\t\tTransactions Menu Screen\n";
            cout <<"==================================================\n";
            cout << "\t[1] Deposit.\n"
                    "\t[2] Withdraw.\n"
                    "\t[3] Total Balances.\n"
                    "\t[4] Main Menu.\n";
            cout <<"==================================================\n";
            short chosenOption = clsInputValidate::readDblNumberBetween(1,4, "Choose what do you want to do? [1 to 4]?");
            _chooseTransaction(chosenOption);
    }
};