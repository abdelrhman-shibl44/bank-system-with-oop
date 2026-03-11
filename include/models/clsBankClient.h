#pragma once
#include "clsPerson.h"
#include <stringlib/clsString.h>
#include "vector"
#include "fstream"
#include "string"
#include <iostream>
using namespace std;
<<<<<<< Updated upstream
class clsBankClient: clsPerson {
=======
class clsBankClient: public clsPerson {
>>>>>>> Stashed changes
    private:
        enum enMode {EmptyMode = 0, UpdateMode = 1};
        enMode _mode;
        string _pinCode;
        string _accountNumber;
        double _accountBalance = 0;

        static clsBankClient _convertLineToRecord(string line){
            vector<string> client = clsString::split(line, "#//#");
            return clsBankClient(enMode::UpdateMode,client[0], client[1], client[2], client[3], client[4], client[5], client[6]);
        }
<<<<<<< Updated upstream
=======
        
        static string _convertRecordToLine(clsBankClient clientData, string delim = "#//#"){
            return(
                clientData.getFirstName() + delim +
                clientData.getLastName() + delim +
                clientData.getEmail() + delim + 
                clientData.getPhone() + delim +
                clientData.getAccountNumber() + delim +
                clientData.getPinCode() + delim +
                to_string(clientData.getAccountBalance())
            );
        }
>>>>>>> Stashed changes
        static clsBankClient _getEmptyClientObj(){
            return clsBankClient(enMode::EmptyMode, "", "", "", "", "", "", "");
        }

        static clsBankClient _findClient(string AccountNumber, string PinCode, bool WithPinCode){
<<<<<<< Updated upstream
=======
            vector<clsBankClient> vClients =  _LoadClientsFromFile();     
            for(clsBankClient &client: vClients){
                client.print();
                if(client._accountNumber == AccountNumber && (!WithPinCode || client._pinCode == PinCode) ){
                    return client;
                }
            }    
            return _getEmptyClientObj();
        }
        
        static vector<clsBankClient> _LoadClientsFromFile(){
>>>>>>> Stashed changes
            fstream file;
            vector<clsBankClient> vClients;
            file.open("Clients.txt", ios::in);
            if(file.is_open()){
                string line;
                while(getline(file, line)){
<<<<<<< Updated upstream
                    clsBankClient client =  _convertLineToRecord(line);
                    if(client._accountNumber == AccountNumber && (!WithPinCode || client._pinCode == PinCode)){
                        file.close();
                        return client;
                    }
                }
                file.close();
            }

            return _getEmptyClientObj();
        }

=======
                    clsBankClient client = _convertLineToRecord(line);
                    client.print();
                    vClients.push_back(client);
                }
                
                file.close();
            }
            return vClients;
        }
        static void _SaveDataToFile(vector<clsBankClient> vClients){
            fstream file;
            file.open("Clients.txt", ios::out);
            if(file.is_open()){
                for(clsBankClient &client: vClients){
                    string line = _convertRecordToLine(client);
                    file << line;
                }
                file.close();
            }
        }
        void _Update(){
            vector<clsBankClient> vClients =  _LoadClientsFromFile();
            for(clsBankClient &client :vClients){
                if(client._accountNumber == getAccountNumber()){
                    client = *this;
                    break;
                }
            }

            _SaveDataToFile(vClients);
        }
>>>>>>> Stashed changes

    public:
        clsBankClient( enMode mode, string firstname, string lastname, string email, string phone, string accountNumber, string pinCode, string accountBalance) 
        :clsPerson(firstname, lastname, email, phone){
            this->_mode = mode;
            this->_pinCode = pinCode;
            this->_accountNumber = accountNumber;
            this->_accountBalance = stod(accountBalance);
        }

        bool isEmptyMode(){
            return _mode == enMode::EmptyMode;
        }

        string getAccountNumber(){
            return _accountNumber;
        }
        void setPinCode(string pinCode){
            _pinCode= pinCode;    
        }
        string getPinCode(){
            return _pinCode;
        }
        void setAccountBalance(double accountBalance){
            _accountBalance = accountBalance;
        }
        double getAccountBalance(){
            return _accountBalance;
        }

        void print(){
            cout << "\nClient Card:";
            cout << "\nFirstName    : " << getFirstName();
            cout << "\nLastName     : " << getLastName();
            cout << "\nFullName     : " << getFullName();
            cout << "\nEmail        : " << getEmail();
            cout << "\nPhone        : " << getPhone();
            cout << "\nAccount Number : " << getAccountNumber();
            cout << "\nPassword     : " << getPinCode();
            cout << "\nBalance      : " << getAccountBalance();
<<<<<<< Updated upstream
=======
            cout << "\n__________________________________________\n";
>>>>>>> Stashed changes
        }

        static clsBankClient Find(string AccountNumber){
            return _findClient(AccountNumber, "", false);
        }
        
        static clsBankClient Find(string AccountNumber, string PinCode){            
            return _findClient(AccountNumber, PinCode, true);
        }

        static bool isClientExist(string AccountNumber){
            clsBankClient client = clsBankClient::Find(AccountNumber);
            return client.isEmptyMode() ? false : true;
        }
<<<<<<< Updated upstream
=======

        enum enSaveResult {svFaild, svSucceeded};
        enSaveResult Save(){
            switch (_mode){
            case enMode::EmptyMode :
                return enSaveResult::svFaild;
            case enMode::UpdateMode:
                _Update();
                return enSaveResult::svSucceeded;
            default:
                return enSaveResult::svFaild;
                break;
            }

        }
        
>>>>>>> Stashed changes
};