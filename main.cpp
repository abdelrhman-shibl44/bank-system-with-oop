#include "./include/models/clsBankClient.h"
int main(){
    clsBankClient client1 = clsBankClient::Find("a140");
    clsBankClient client1 = clsBankClient::Find("a140", "1234");
    client1.print();
    clsBankClient::isClientExist("a140") ? cout << "yes" : cout << "no";
    return 0;
}