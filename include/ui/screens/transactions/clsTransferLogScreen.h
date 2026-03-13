#pragma once
using namespace std;
#include <iostream>
#include "inputValidate/clsInputValidate.h"
#include "../../../../include/models/clsBankClient.h"
#include "../../clsScreen.h"
#include "iomanip"
class clsTransferLogScreen : protected clsScreen  {
    static void _PrintTransferLog(clsBankClient::stRegisterTransferLogs log){
        cout << "   | " << left << setw(16) <<  log.DateTime;
        cout << "   | " << left << setw(6) <<  log.accountNubmer1;
        cout << "   | " << left << setw(6) <<  log.accountNubmer2;
        cout << "   | " << left << setw(12) <<  log.transferAmount;
        cout << "   | " << left << setw(12) <<  log.client1Amount;
        cout << "   | " << left << setw(12) <<  log.client2Amount;   
        cout << "   | " << left << setw(12) <<  log.userName << endl;
    }
    
    public: 
        static void ShowTransferLog(){
            system("cls");
            vector<clsBankClient::stRegisterTransferLogs> vTransferLogs =  clsBankClient::GetTransferLogs() ;
            string title = "Transfer Log Screen";
            string subTitle= "Transfer Logs (" + to_string(vTransferLogs.size()) + ")";
            _DrawScreenHeader(title, subTitle);
            cout << "   | " << left << setw(16) << " Date&Time";
            cout << "   | " << left << setw(6) << "s.Acct";
            cout << "   | " << left << setw(6) << "d.Acct";
            cout << "   | " << left << setw(12) << "Transfer Amount";
            cout << "   | " << left << setw(12) << "s.Balance";
            cout << "   | " << left << setw(12) << "d.Balance";
            cout << "   | " << left << setw(12) << "UserName";
            cout << "   \n--------------------------------------------------------------------------------------------------\n";
            if(vTransferLogs.size() == 0){
                cout << "\n\t\t\t\tNo transfer logs in the list\n";
                cout << "   \n--------------------------------------------------------------------------------------------------\n";
                return;
            }

            for(clsBankClient::stRegisterTransferLogs &log: vTransferLogs){
                _PrintTransferLog(log);
                cout << endl;
            }
            cout << "   \n--------------------------------------------------------------------------------------------------\n";
        }
};
            
