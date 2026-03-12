#pragma once

#define CLSPERSON_H

#include "iostream"
#include <vector>
#include <fstream>
#include "../../include/models/clsPerson.h"
#include "stringlib/clsString.h"
using namespace std;

class clsUser : public clsPerson{
    enum enMode {EmptyMode = 0, UpdateMode, ADDMode, DeleteMode};
    enMode _mode;
    string _userName;
    string _password;
    int _permissions;
    bool markForDeletion;

    static clsUser _getEmptyUserObj(){
        return clsUser(enMode::EmptyMode, "", "", "", "", "", "", 0);
    }
    static clsUser _findUser(string Username, string Password, bool WithPassword){
        fstream file;
        vector<clsUser> vUsers;
        file.open("Users.txt", ios::in);
        if(file.is_open()){
            string line;
            while(getline(file, line)){
                clsUser user =  _convertLineToRecord(line);
                if(user._userName == Username && (!WithPassword || user._password == Password)){
                    file.close();
                    return user;
                }
            }
            file.close();
        }

        return _getEmptyUserObj();
    }

    string _convertLogRecordToLine(string delim = "#//#"){
        return clsDate::GetSystemDateTimeString() + " " +  this->_userName 
        + delim + this->_password +  delim + to_string(this->_permissions);
    }

    public:
        enum enUserPermissions {
        ALL_P = -1, P_LIST_CLIENTS = 1, P_ADD_CLIENTS = 2, P_DELETE_CLIENTS = 4,
        P_UPDATE_CLIENTS = 8, P_FIND_CLIENTS = 16 , P_TRANSACTIONS = 32, P_MANAGE_USERS = 64 };
        clsUser(enMode mode,string firstname, string lastname, string email, string phone, string userName, string password, int permissions)
        :clsPerson(firstname, lastname, email, phone){
            _mode = mode;
            _userName = userName;
            _password = password;
            _permissions = permissions;
        }   

        bool isEmptyMode(){
            return _mode == enMode::EmptyMode;
        }
        string getUserName(){
            return _userName;
        }
        void setPassword(string password){
            _password = password;
        }
        string getPassword(){
            return  _password;
        }
        void setPermissions(int permissions){
            _permissions = permissions;
        }
        int getPermissions(){
            return _permissions;
        }

        bool checkAccessRights(enUserPermissions permissoin){
            if(this->_permissions == enUserPermissions::ALL_P) return true;
            if((permissoin& this->_permissions) == permissoin) return true;
            return false;
        }

        static clsUser _convertLineToRecord(string line){
            vector<string> client = clsString::split(line, "#//#");
            return clsUser(enMode::UpdateMode,client[0], client[1], client[2], client[3], client[4], client[5], stoi(client[6]));
        }  
        
        static string _convertRecordToLine(clsUser clientData, string delim = "#//#"){
            return(
                clientData.getFirstName() + delim +
                clientData.getLastName() + delim +
                clientData.getEmail() + delim + 
                clientData.getPhone() + delim +
                clientData.getUserName() + delim +
                clientData.getPassword() + delim + 
                to_string(clientData.getPermissions())
            );
        }

        static vector<clsUser> _LoadUsersFromFile(){
            fstream file;
            vector<clsUser> vUsers;
            file.open("Users.txt", ios::in);
            if(file.is_open()){
                string line;
                while(getline(file, line)){
                    clsUser client =  _convertLineToRecord(line);
                    vUsers.push_back(client);
                }
                file.close();
            }

            return vUsers;
        }

        static void _SaveDataToFile(vector<clsUser> vUsers){
            fstream file;
            file.open("Users.txt", ios::out);
            if(file.is_open()){
                for(clsUser &user: vUsers){
                    if(!user.markForDeletion){
                        string line = _convertRecordToLine(user);
                        file << line << endl;
                    }
                }
                file.close();
            }
        }
        
        void _Add(){
            vector<clsUser> vUsers =  _LoadUsersFromFile();
            vUsers.push_back(*this);
            _SaveDataToFile(vUsers);
        }

        void _Update(){
            vector<clsUser> vClients =  _LoadUsersFromFile();
            for(clsUser &client :vClients){
                if(client._userName == getUserName()){
                    client = *this;
                    break;
                }
            }

            _SaveDataToFile(vClients);
        }

        bool Delete(string username){
            vector<clsUser> vClients =  _LoadUsersFromFile();
            for(clsUser &client :vClients){
                if(client._userName == getUserName()){
                    client.markForDeletion = true;
                    break;
                }
            }
            
            _SaveDataToFile(vClients);
            *this = _getEmptyUserObj();
            return true;
        }

        static clsUser Find(string UserName){
            return _findUser(UserName, "", false);
        }
        
        static clsUser Find(string UserName, string PinCode){            
            return _findUser(UserName, PinCode, true);
        }

        static vector<clsUser> GetUsersList(){
            return  _LoadUsersFromFile();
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
        void _RegisterLoginLog(){
                fstream file;
                file.open("registerLoginLog.txt", ios::out | ios::app);
                if(file.is_open()){
                        string line = _convertLogRecordToLine();
                        file << line << endl;
                    file.close();
                }
            }

            static bool isUserExist(string username){
                clsUser user =  Find(username);
                return !user.isEmptyMode();
        }

        static clsUser _getAddUserObj(string username){
            return clsUser(enMode::ADDMode,"","","","",username,"",0);
        } 
    };