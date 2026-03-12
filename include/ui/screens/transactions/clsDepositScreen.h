#pragma once
using namespace std;
#include <iostream>
#include "inputValidate/clsInputValidate.h"
#include "../../clsScreen.h"
#include "../../../../include/models/clsBankClient.h"
class clsDepositScreen : protected clsScreen  {
    
    public: 
        static void AddNewClient(){
            _DrawScreenHeader("Deposit Screen");
            
        }
};