#include <iostream>
#include "clsScreen.h"
#include "clsBankClient.h"
#include "/home/yahya/C++ Library/clsInputValidate.h"

using namespace std;


class clsDepositScreen : protected clsScreen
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

    static float _ReadDepositAmount()
    {
        float Amount;

        cout << "\n\nPlease enter deposit amount: ";
        Amount = clsInputValidate::ReadPositiveFloatNumber();
        
        return Amount;
    }


public:

    static void ShowDepositScreen()
    {
        _DrawScreenHeader("\n\t Deposit Screen");

        string AccountNumber = "";

        cout << "\nEnter Account Number: ";
        AccountNumber = clsInputValidate::ReadString();

        while (!clsBankClient::IsClientExist(AccountNumber))
        {
            cout << "\nAccount Number [" << AccountNumber << "] does not exist. Enter again: ";
            AccountNumber = clsInputValidate::ReadString();
        }
        
        clsBankClient Client = clsBankClient::Find(AccountNumber);
        _Print(Client);

        float Amount = 0;
        Amount = _ReadDepositAmount();

        char ConfirmDeposit = 'y';

        cout << "\nAre you sure you want to perform this transaction? (Press : y) ";
        ConfirmDeposit = clsInputValidate::ReadChar("Invalid input! Enter again: ");

        if (ConfirmDeposit == 'y' || ConfirmDeposit == 'Y')
        {
            Client.Deposit(Amount);
            cout << "\nAmount deposited successfully.";
            cout << "\nNew balance is: " << Client.Balance();
        }
        else
        {
            cout << "\nOperation was cancelled.";
        }
    }

};