#pragma once

#include <iostream>
#include "clsScreen.h"
#include "clsBankClient.h"
#include "clsMainScreen.h"
#include "/home/yahya/C++ Library/clsInputValidate.h"

using namespace std;



class clsDeleteClientScreen : protected clsScreen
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


public:

    static void ShowDeleteClientScreen()
    {
        if (!_CheckAccessRight(clsUser::enPermissions::pDeleteClient))
        {
            return;
        }

        _DrawScreenHeader("\n\tDelete Client Screen");

        string AccountNumber = "";

        cout << "\nEnter Account Number: ";
        AccountNumber = clsInputValidate::ReadString();

        if (!clsBankClient::IsClientExist(AccountNumber))
        {
            cout << "\n\nAccount Number [" << AccountNumber << "] does not exist.";
        }
        else
        {
            clsBankClient Client = clsBankClient::Find(AccountNumber);
            _Print(Client);

            char ConfirmDelete = 'y';

            cout << "\nAre you sure you want to delete Client [" << Client.AccountNumber() << "]? (y/n): ";
            ConfirmDelete = clsInputValidate::ReadChar("\nInvalid character! Try (y/n): ");

            if (ConfirmDelete == 'y' || ConfirmDelete == 'Y')
            {
                bool Result = Client.Delete();

                if (Result)
                {
                    cout << "\nAccount Number Deleted successfully.";
                    _Print(Client);
                }
                else
                {
                    cout << "\nError. Client was not deleted.";
                }
            }

        }

    }

};