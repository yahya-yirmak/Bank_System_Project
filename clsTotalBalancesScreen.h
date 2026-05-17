#include <iostream>
#include "clsScreen.h"
#include "clsBankClient.h"
#include "/home/yahya/C++ Library/clsInputValidate.h"

using namespace std;


class clsTotalBalancesScreen : protected clsScreen
{

private:

    static void _PrintClientRecord(clsBankClient Client)
    {
        cout << "| " << setw(18) << left << Client.AccountNumber();
        cout << "| " << setw(28) << left << Client.FullName();
        cout << "| " << setw(18) << left << Client.Balance();
    }

public:

    static void ShowTotalBalancesScreen()
    {
        _DrawScreenHeader("\n\t Show Total Balances Screen");

        cout << "\n______________________________________________________________\n\n";
        cout << setw(20) << left << "| Account Number";
        cout << setw(30) << left << "| Client Name";
        cout << setw(20) << left << "| Balance";
        cout << "\n______________________________________________________________\n\n";

        vector <clsBankClient> vClients = clsBankClient::GetClients();
        float TotalBalances = clsBankClient::GetTotalBalances();

        if (vClients.size() == 0)
        {
            cout << "\n\nNo Clients available at the moment.";
        }
        else
        {
            for (clsBankClient Client : vClients)
            {
                _PrintClientRecord(Client);
                cout << "\n";
            }
        }

        cout << "\n______________________________________________________________\n\n";

        cout << "\t\t Total Balances: " << TotalBalances;
    }


};