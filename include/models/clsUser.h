#pragma once

#include "iostream"
#include <vector>
#include <fstream>
#include "../../include/models/clsPerson.h"
#include "stringlib/clsString.h"
#include "datelib/clsDate.h"
using namespace std;

class clsUser : public clsPerson{
    public:
        struct stLoginRegisterRecord{
            string DateTime;
            string UserName;
            string Password;
            int Permissions;
        };

    private:
        enum enMode {EmptyMode = 0, UpdateMode, ADDMode, DeleteMode};
        enMode _mode;
        string _userName;
        string _password;
        int _permissions;
        bool markForDeletion = false;
    
    static stLoginRegisterRecord _convertLogLinesToRecords(string line){
        cout << "here is the line " << line << endl;
        stLoginRegisterRecord LoginRegisterRecord;
        vector<string> vLoggedUserInfo = clsString::split(line, "#//#");
        LoginRegisterRecord.DateTime = vLoggedUserInfo[0];
        LoginRegisterRecord.UserName = vLoggedUserInfo[1];
        LoginRegisterRecord.Password = vLoggedUserInfo[2];
        LoginRegisterRecord.Permissions = stoi(vLoggedUserInfo[3]);
        return LoginRegisterRecord;
    } 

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
                if(user._userName == Username && (!WithPassword ||  clsString::decryptText(user._password, 5) == Password)){
                    file.close();
                    return user;
                }
            }
            file.close();
        }

        return _getEmptyUserObj();
    }

    static clsUser _convertLineToRecord(string line){
            vector<string> user = clsString::split(line, "#//#");
            return clsUser(enMode::UpdateMode,user[0], user[1], user[2], user[3], user[4], user[5], stoi(user[6]));
        }  
        
    static string _convertRecordToLine(clsUser userData, string delim = "#//#"){
            return(
                userData.getFirstName() + delim +
                userData.getLastName() + delim +
                userData.getEmail() + delim + 
                userData.getPhone() + delim +
                userData.getUserName() + delim +
                userData.getPassword() + delim + 
                to_string(userData.getPermissions())
            );
    }


    string _convertLogRecordToLine(string delim = "#//#"){
        return clsDate::GetSystemDateTimeString() + delim +
        this->_userName + delim +
        this->_password + delim +
        to_string(this->_permissions);
    } 
        
    public:
        enum enUserPermissions {
        ALL_P = -1, P_LIST_CLIENTS = 1, P_ADD_CLIENTS = 2, P_DELETE_CLIENTS = 4,
        P_UPDATE_CLIENTS = 8, P_FIND_CLIENTS = 16 , P_TRANSACTIONS = 32, P_MANAGE_USERS = 64, P_LOGIN_LOGS = 128, P_TRANSFER_LOGS = 256};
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
            _password = clsString::encryptText(password,5);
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

        static vector<clsUser> _LoadUsersFromFile(){
            fstream file;
            vector<clsUser> vUsers;
            file.open("Users.txt", ios::in);
            if(file.is_open()){
                string line;
                while(getline(file, line)){
                    clsUser user =  _convertLineToRecord(line);
                    vUsers.push_back(user);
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
            vector<clsUser> vUsers =  _LoadUsersFromFile();
            for(clsUser &user :vUsers){
                if(user._userName == this->_userName){
                    user = *this;
                    break;
                }
            }

            _SaveDataToFile(vUsers);
        }

        bool Delete(){
            vector<clsUser> vUsers =  _LoadUsersFromFile();
            for(clsUser &user :vUsers){
                if(user._userName == this->_userName){
                    user.markForDeletion = true;
                    break;
                }
            }
            
            _SaveDataToFile(vUsers);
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
        void RegisterLoginLog(){
                fstream file;
                file.open("registerLoginLog.txt", ios::out | ios::app);
                if(file.is_open()){
                        string line = _convertLogRecordToLine();
                        file << line << endl;
                    file.close();
                }
        }
        static vector<stLoginRegisterRecord> GetLoggedUserInfo(){
                fstream file;
                vector<stLoginRegisterRecord> vLoggedUsers;
                file.open("registerLoginLog.txt", ios::in);
                if(file.is_open()){
                    string line;
                    while(getline(file, line)){
                        stLoginRegisterRecord user = _convertLogLinesToRecords(line);
                        cout << "hi" << user.UserName << endl;
                        cout << "password" << user.Password << endl;
                        vLoggedUsers.push_back(user);
                    }
                    file.close();
                }

                return vLoggedUsers;
            }

            static bool isUserExist(string username){
                clsUser user =  Find(username);
                return !user.isEmptyMode();
        }

        static clsUser _getAddUserObj(string username){
            return clsUser(enMode::ADDMode,"","","","",username,"",0);
        } 
    };