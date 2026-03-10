#pragma once

#define CLSPERSON_H

#include "iostream"
using namespace std;

class clsPerson{
    private:
        string _FirstName;
        string _LastName;
        string _Email;
        string _Phone;

    public:
        clsPerson(string firstname, string lastname, string email, string phone){
            _FirstName = firstname;
            _LastName = lastname;
            _Email = email;
            _Phone = phone;
        }

        void setFirstName(string firstname){
            _FirstName = firstname;    
        }
        string getFirstName(){
            return _FirstName;
        }
        void setLastName(string lastName){
            _LastName = lastName;    
        }
        string getLastName(){
            return _LastName;
        }
        string getFullName(){
            return _FirstName + " " + _LastName;
        }
        void setEmail(string email){
            _Email = email;    
        }
        string getEmail(){
            return _Email;
        }
        void setPhone(string phone){
            _Phone = phone;    
        }
        string getPhone(){
            return _Phone;
        }
        
    };