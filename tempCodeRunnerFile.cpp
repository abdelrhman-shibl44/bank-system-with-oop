while(!clsBankClient::isClientExist(accountNumber)){
        cout << "Client Not Exist Please Enter Another one: \n";
        accountNumber =  clsInputValidate::readString("Please Enter the Account number you want to update? ");
    }