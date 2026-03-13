#pragma once
#include "clsPerson.h"
#include <stringlib/clsString.h>
#include "vector"
#include "fstream"
#include "string"
#include <iostream>
using namespace std;

class clsBankClient: public clsPerson {
    private:
        enum enMode {EmptyMode = 0, UpdateMode, ADDMode, DeleteMode};
        enMode _mode;
        string _pinCode;
        string _accountNumber;
        double _accountBalance = 0;
        bool markForDeletion = false;

        static clsBankClient _convertLineToRecord(string line){
            vector<string> client = clsString::split(line, "#//#");
            return clsBankClient(enMode::UpdateMode,client[0], client[1], client[2], client[3], client[4], client[5], stod(client[6]));
        }  
        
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
        static clsBankClient _getEmptyClientObj(){
            return clsBankClient(enMode::EmptyMode, "", "", "", "", "", "", 0);
        }

        static clsBankClient _findClient(string AccountNumber, string PinCode, bool WithPinCode){
            fstream file;
            vector<clsBankClient> vClients;
            file.open("Clients.txt", ios::in);
            if(file.is_open()){
                string line;
                while(getline(file, line)){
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
        
        static vector<clsBankClient> _LoadClientsFromFile(){
            fstream file;
            vector<clsBankClient> vClients;
            file.open("Clients.txt", ios::in);
            if(file.is_open()){
                string line;
                while(getline(file, line)){
                    clsBankClient client =  _convertLineToRecord(line);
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
                    if(!client.markForDeletion){
                        string line = _convertRecordToLine(client);
                        file << line << endl;
                    }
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

        void _Add(){
            vector<clsBankClient> vClients =  _LoadClientsFromFile();
            vClients.push_back(*this);
            _SaveDataToFile(vClients);
        }

    public:
        clsBankClient( enMode mode, string firstname, string lastname, string email, string phone, string accountNumber, string pinCode, double accountBalance) 
        :clsPerson(firstname, lastname, email, phone){
            this->_mode = mode;
            this->_pinCode = pinCode;
            this->_accountNumber = accountNumber;
            this->_accountBalance = accountBalance;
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

        bool Delete(string accountNumber){
            vector<clsBankClient> vClients =  _LoadClientsFromFile();
            for(clsBankClient &client :vClients){
                if(client._accountNumber == getAccountNumber()){
                    client.markForDeletion = true;
                    break;
                }
            }
            _SaveDataToFile(vClients);
            *this = _getEmptyClientObj();
            return true;
        }

        static vector<clsBankClient> GetClientsList(){
            return  _LoadClientsFromFile();
        }

        static double GetTotalBalance(){
            vector<clsBankClient> vClients = _LoadClientsFromFile();
            double totalBalance = 0;

            for(clsBankClient &client: vClients){
                totalBalance += client._accountBalance;
            }
            
            return totalBalance;
        }

        void Deposit(double depositAmount){
            _accountBalance += depositAmount;
            Save();
        }
        
        bool WithDraw(double withDrawAmount){
            if(withDrawAmount > _accountBalance ){
                return false;
            }else{
                _accountBalance -= withDrawAmount;
                Save();
            }
            return true;
        }

        bool Transfer(double transferAmount, clsBankClient &toClient){
            if(WithDraw(transferAmount)){
                toClient.Deposit(transferAmount);
                return true;
            }
            return false;
        }

        enum enSaveResult {svFaild, svSucceeded};
        enSaveResult Save(){
            switch (_mode){
            case enMode::EmptyMode :
                return enSaveResult::svFaild;
            case enMode::UpdateMode:
                _Update();
                return enSaveResult::svSucceeded;
            case enMode::ADDMode:
                _Add();
                _mode = enMode::UpdateMode;
                return enSaveResult::svSucceeded;
            default:
                return enSaveResult::svFaild;
                break;
            }

        }

        static clsBankClient _getAddClientObj(string accountNumber){
            return clsBankClient(enMode::ADDMode,"","","","",accountNumber,"",0);
        }
};