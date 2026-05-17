#include <iostream>
#include "clsScreen.h"
#include "clsBankClient.h"
#include "/home/yahya/C++ Library/clsInputValidate.h"
#include "/home/yahya/C++ Library/clsString.h"

using namespace std;


class clsAddNewClientScreen : protected clsScreen
{

private:

    static void _ReadClientData(clsBankClient &Client)
    {
        string FirstName = "";
        cout << "\nEnter First Name: ";
        cin >> FirstName;
        Client.setFirstName(FirstName);

        string LastName = "";
        cout << "\nEnter Last Name: ";
        cin >> LastName;
        Client.setLastName(LastName);

        string Email = "";
        cout << "\nEnter Email: ";
        cin >> Email;
        Client.setEmail(Email);

        string Phone = "";
        cout << "\nEnter Phone: ";
        cin >> Phone;
        Client.setPhone(Phone);

        string PinCode = "";
        cout << "\nEnter PineCode: ";
        cin >> PinCode;
        Client.setPinCode(PinCode);

        float Balance;
        cout << "\nEnter Balance: ";
        cin >> Balance;
        Client.setBalance(Balance);
    }


public:

    static void ShowAddNewClientScreen()
    {
        if (!_CheckAccessRight(clsUser::enPermissions::pAddClient))
        {
            return;
        }

        _DrawScreenHeader("\n\tAdd New Client Screen");

        string AccountNumber = "";

        cout << "\nEnter Account Number: ";
        AccountNumber = clsInputValidate::ReadString();

        while (clsBankClient::IsClientExist(AccountNumber))
        {
            cout << "Account Number [" << AccountNumber << "] already exists! Try another one: ";
            AccountNumber = clsInputValidate::ReadString();
        }
        
        clsBankClient NewClient = clsBankClient::GetAddNewClientObject(AccountNumber);
        _ReadClientData(NewClient);

        clsBankClient::enSaveResults Result = NewClient.Save();

        switch (Result)
        {
        case clsBankClient::enSaveResults::svSucceeded:
            cout << "\nClient updated successfully :-)";
            break;

        case clsBankClient::enSaveResults::svFailedEmptyObject:
            cout << "Error! Account was not saved because it's empty.";
            break;

        case clsBankClient::enSaveResults::svFailedAccountNumberExists:
            cout << "\nError account was not saved because account number is used!\n";
            break;
        }
    }

};