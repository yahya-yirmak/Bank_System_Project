#pragma once
#include <iostream>
#include "clsScreen.h"
#include "clsBankClient.h"
#include "/home/yahya/C++ Library/clsInputValidate.h"

using namespace std;


class clsUpdateClientScreen : protected clsScreen
{

private:

    static void _Print(clsBankClient Client)
    {
        cout << "\n\tClient Card: ";
        cout << "\n-----------------------------";
        cout << "\nFirstName     : " << Client.FirstName();
        cout << "\nLastName      : " << Client.LastName();
        cout << "\nEmail         : " << Client.Email();
        cout << "\nPhone         : " << Client.Phone();
        cout << "\nAccountNumber : " << Client.AccountNumber();
        cout << "\nPinCode       : " << Client.PinCode();
        cout << "\nBalance       : " << Client.Balance();
        cout << "\n-----------------------------";
    }

    static void _ReadClientInfo(clsBankClient &Client)
    {
        string FirstName;
        cout << "\nEnter FirstName: ";
        cin >> FirstName;
        Client.setFirstName(FirstName);

        string LastName;
        cout << "\nEnter LastName: ";
        cin >> LastName;
        Client.setLastName(LastName);

        string Email;
        cout << "\nEnter Email: ";
        cin >> Email;
        Client.setEmail(Email);

        string Phone;
        cout << "\nEnter Phone: ";
        cin >> Phone;
        Client.setPhone(Phone);

        string PinCode;
        cout << "\nEnter Pincode: ";
        cin >> PinCode;
        Client.setPinCode(PinCode);

        float Balance;
        cout << "\nEnter Balance: ";
        cin >> Balance;
        Client.setBalance(Balance);
    }


public:

    static void ShowUpdateClientScreen()
    {
        if (!_CheckAccessRight(clsUser::enPermissions::pUpdateClient))
        {
            return;
        }

        _DrawScreenHeader("\n\tUpdate Client Screen");

        string AccountNumber = "";

        cout << "\nEnter Account Number: ";
        AccountNumber = clsInputValidate::ReadString();

        while (!clsBankClient::IsClientExist(AccountNumber))
        {
            cout << "\nAccount Number [" << AccountNumber << "] does not exist. Try another one: ";
            AccountNumber = clsInputValidate::ReadString();
        }
     
        clsBankClient Client = clsBankClient::Find(AccountNumber);
        _Print(Client);

        cout << "\n\nUpdating Client Info: \n";

        _ReadClientInfo(Client);

        clsBankClient::enSaveResults Result = Client.Save();

        switch (Result)
        {
        case clsBankClient::enSaveResults::svSucceeded:
            cout << "\nClient updated successfully.\n";
            _Print(Client);
            break;

        case clsBankClient::enSaveResults::svFailedEmptyObject:
            cout << "\nError! Empty Object.";
            break;
        }
    }

};