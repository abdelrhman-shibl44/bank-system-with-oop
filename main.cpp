#include "./include/models/clsBankClient.h"
<<<<<<< Updated upstream
int main(){
    clsBankClient client1 = clsBankClient::Find("a140");
    clsBankClient client1 = clsBankClient::Find("a140", "1234");
    client1.print();
    clsBankClient::isClientExist("a140") ? cout << "yes" : cout << "no";
=======
#include "inputvalidate/clsInputValidate.h"

enum enInput {FirstName = 1, LastName, Email, Phone, PinCode, AccountBalance, Exist};

void readClientInfo(enInput input,clsBankClient& client){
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
    case enInput::Exist :
        break;
    default:
    if(oldClient == client){
        return clsBankClient::
    }
        break;
    }
}

void chooseWhatToUpdate(clsBankClient& client){
    int number;
    do{
        number = clsInputValidate::readDblNumberBetween(1,7,
            "\nChoose a Field to Update\n\n"
            "[1] FirstName        [2] LastName\n"
            "[3] Email            [4] Phone\n"
            "[5] PinCode          [6] Account Balance\n"
            "[7] Exit\n\n"
            "Choose: ");
        readClientInfo((enInput)number, client);
    }while((enInput)number != enInput::Exist);
}

void UpdateClient(){
    string accountNumber =  clsInputValidate::readString("\nPlease Enter the Account number you want to update? ");
    while(!clsBankClient::isClientExist(accountNumber)){
        cout << "Client Not Exist Please Enter Another one: \n";
        accountNumber =  clsInputValidate::readString("Please Enter the Account number you want to update? ");
    }
    clsBankClient client = clsBankClient::Find(accountNumber);
    client.print();
    chooseWhatToUpdate(client);
    
    if(client.Save() == clsBankClient::enSaveResult::svSucceeded){
        client.print();
        cout << "\nClient updated Successfully \n";
    }else{
        cout << "\nFaild to update file \n";
    }

}
int main(){
    // clsBankClient client1 = clsBankClient::Find("a140");
    // clsBankClient client1 = clsBankClient::Find("a140", "1234");
    // client1.Update();
    // clsBankClient::isClientExist("a140") ? cout << "yes" : cout << "no";
    
    UpdateClient();
    system("pause>0");
>>>>>>> Stashed changes
    return 0;
}