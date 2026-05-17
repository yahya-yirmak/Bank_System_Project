#include <iostream>
#include "clsScreen.h"
#include "clsBankClient.h"
#include "/home/yahya/C++ Library/clsInputValidate.h"

using namespace std;



class clsFindClientScreen : protected clsScreen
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

    static void ShowFindClientScreen()
    {
        if (!_CheckAccessRight(clsUser::enPermissions::pFindClient))
        {
            return;
        }

        _DrawScreenHeader("\n\tFind Client Screen");

        string AccountNumber = "";

        cout << "\nEnter Account Number: ";
        AccountNumber = clsInputValidate::ReadString();


        if (clsBankClient::IsClientExist(AccountNumber))
        {
            clsBankClient Client = clsBankClient::Find(AccountNumber);
            _Print(Client);
        }
        else
        {
            cout << "\nAccount Number [" << AccountNumber << "] does not exist.";
        }

    }

};
