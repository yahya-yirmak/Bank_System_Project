#pragma once

#include <iostream>
#include "clsScreen.h"
#include "clsUser.h"
#include "clsBankClient.h"
#include "/home/yahya/C++ Library/clsInputValidate.h"

using namespace std;



class clsTransferScreen : protected clsScreen
{

private:

    static void _PrintClientCard(clsBankClient Client)
    {
        cout << "\n\tClient Card";
        cout << "\n-------------------------------";
        cout << "\nFullName   : " << Client.FullName(); 
        cout << "\nAcc. Number: " << Client.AccountNumber();
        cout << "\nBalance    : " << Client.Balance();
        cout << "\n-------------------------------";

    }


public:

    static void ShowTransferScreen()
    {
        _DrawScreenHeader("\n\t\tTransfer Screen");

        string AccountNumber = "";

        cout << "\nPlease enter account number to transfer From: ";
        AccountNumber = clsInputValidate::ReadString();

        while (!clsBankClient::IsClientExist(AccountNumber))
        {
            cout << "\n" << AccountNumber << " does not exist. Enter another one: ";
            AccountNumber = clsInputValidate::ReadString();
        }
        
        clsBankClient FromClient = clsBankClient::Find(AccountNumber);
        _PrintClientCard(FromClient);

        cout << "\n\nPlease enter account number to transfer To: ";
        AccountNumber = clsInputValidate::ReadString();

        while (!clsBankClient::IsClientExist(AccountNumber))
        {
            cout << "\n" << AccountNumber << " does not exist. Enter another one: ";
            AccountNumber = clsInputValidate::ReadString();
        }

        clsBankClient ToClient = clsBankClient::Find(AccountNumber);
        _PrintClientCard(ToClient);

        float Amount = 0;
        cout << "\n\nEnter Transfer Amount: ";
        Amount = clsInputValidate::ReadFloatNumber();


        
        char ConfirmTransfer  ='n';

        cout << "\nAre you sure you want to perform this operation? y/n? ";
        ConfirmTransfer = clsInputValidate::ReadChar("Invalid Character. Try y/n : ");

        if (ConfirmTransfer == 'y' || ConfirmTransfer == 'Y')
        {
            clsBankClient::enTransferResult Result = FromClient.Transfer(ToClient, Amount);

            switch (Result)
            {
            case clsBankClient::enTransferResult::enSucceeded:
                cout << "\nTransfer Done Successfully.\n";
                break;
            
            case clsBankClient::enTransferResult::enFailedAmount:
                cout << "\nTransfer Failed. Amount exceeds balance.\n";
                break;
            }
        }
        else
        {
            cout << "\nTranfer Cancelled.\n";
        }

        _PrintClientCard(FromClient);
        cout << endl;
        _PrintClientCard(ToClient);
    }

};