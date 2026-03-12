#pragma once
using namespace std;
#include <iostream>
#include "inputValidate/clsInputValidate.h"
#include "../../clsScreen.h"
#include "../../../../include/models/clsBankClient.h"
class clsWithDrawScreen : protected clsScreen  {
    
    public: 
        static void AddNewClient(){
            _DrawScreenHeader("Withdraw Screen");
            
        }
};