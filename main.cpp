#include "./include/models/clsBankClient.h"
#include "inputValidate/clsInputValidate.h"


enum enInput {FirstName = 1, LastName, Email, Phone, PinCode, AccountBalance, All, Exist};

void readClientInfo(enInput input,clsBankClient& client,short remainingFields){
    switch (input){
    case enInput::FirstName :
        client.setFirstName(clsInputValidate::readString("Enter First Name: "));     
        break;
    case enInput::LastName :
        client.setLastName(clsInputValidate::readString("Enter Last Name: "));
        break;
    case enInput::Email :
        client.setEmail(clsInputValidate::readString("Enter Email: "));
        break;
    case enInput::Phone :
        client.setPhone(clsInputValidate::readString("Enter Phone: "));
        break;
    case enInput::PinCode :
        client.setPinCode(clsInputValidate::readString("Enter PinCode: "));
        break;
    case enInput::AccountBalance :
        client.setAccountBalance(clsInputValidate::readDblNumber("Enter Account Balance: "));
        break;
    case enInput::All :
            readClientInfo(enInput::FirstName, client, remainingFields - 1);
            readClientInfo(enInput::LastName, client, remainingFields - 1);
            readClientInfo(enInput::Email, client, remainingFields - 1);
            readClientInfo(enInput::Phone, client, remainingFields - 1);
            readClientInfo(enInput::PinCode, client, remainingFields - 1);
            readClientInfo(enInput::AccountBalance, client, remainingFields - 1);
            
        break;
    case enInput::Exist :
        break;
    default:
        cout << "Invalid Input \n";
        break;
    }
}

void chooseWhatToUpdate(clsBankClient& client, bool add){
    int number;
    do{
        add ? number = 7 : number = clsInputValidate::readDblNumberBetween(1,7,
            "\nChoose a Field to Update\n\n"
            "[1] FirstName        [2] LastName\n"
            "[3] Email            [4] Phone\n"
            "[5] PinCode          [6] Account Balance\n"
            "[7] All          [8] Exit\n\n"
            "Choose: ");
        readClientInfo((enInput)number, client, number);
    }while(!add ? (enInput)number != enInput::Exist : false);
}

void UpdateClient(){
    string accountNumber =  clsInputValidate::readString("\nPlease Enter the Account number you want to update? ");
    while(!clsBankClient::isClientExist(accountNumber)){
        cout << "Client Not Exist Please Enter Another one: \n";
        accountNumber =  clsInputValidate::readString("Please Enter the Account number you want to update? ");
    }
    clsBankClient client = clsBankClient::Find(accountNumber);
    client.print();
    chooseWhatToUpdate(client, false);
    
    if(client.Save() == clsBankClient::enSaveResult::svSucceeded){
        client.print();
        cout << "\nClient updated Successfully \n";
    }else{
        cout << "\nFaild to update file \n";
    }

}

void AddNewClient(){
    string accountNumber =  clsInputValidate::readString("\nEnter a new Account Number? ");
    while(clsBankClient::isClientExist(accountNumber)){
        cout << "Client Already Exist Please Enter Another one: \n";
        accountNumber =  clsInputValidate::readString("Please Enter a New Account number? ");
    }

    clsBankClient client = clsBankClient::_getAddClientObj(accountNumber);
    chooseWhatToUpdate(client, true);
    clsBankClient::enSaveResult result = client.Save();
    
    if(result == clsBankClient::enSaveResult::svSucceeded){
        client.print();
        cout << "\nClient updated Successfully \n";
    }else{
        cout << "\nFaild to update file \n";
    }

}

int main(){
    // clsBankClient client1 = clsBankClient::Find("a140");
    // clsBankClient client1 = clsBankClient::Find("a140", "1234");
    // client1.print();
    // clsBankClient::isClientExist("a140") ? cout << "yes" : cout << "no";
    UpdateClient();
    // AddNewClient();
    return 0;
}