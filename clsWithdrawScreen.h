#include <iostream>
#include "clsScreen.h"
#include "clsBankClient.h"
#include "/home/yahya/C++ Library/clsInputValidate.h"

using namespace std;


class clsWithdrawScreen : protected clsScreen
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

    static float _ReadWithdrawAmount()
    {
        float Amount;

        cout << "\n\nPlease enter withdraw amount: ";
        Amount = clsInputValidate::ReadPositiveFloatNumber();

        return Amount;
    }


public:

    static void ShowWithdrawScreen()
    {
        _DrawScreenHeader("\n\tWithdraw Screen");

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

        float Amount = _ReadWithdrawAmount();

        bool WithdrawResult = Client.Withdraw(Amount);

        if (WithdrawResult)
        {
            cout << "\nSuccessful withdraw.";
            cout << "\nNew Balance is: " << Client.Balance();
        }
        else
        {
            cout << "\nError! Your balance is insuffisant.";
        }
    }


};