#include <iostream>
#include <iomanip>
#include "clsBankClient.h"
#include "clsScreen.h"

using namespace std;


class clsListClientScreen : protected clsScreen
{

private:

    static void _PrintClientRecordLine(clsBankClient Client)
    {
        cout << "| " << left << setw(18) << Client.AccountNumber();
        cout << "| " << left << setw(18) << Client.FullName();
        cout << "| " << left << setw(15) << Client.Phone();
        cout << "| " << left << setw(18) << Client.Email();
        cout << "| " << left << setw(12) << Client.PinCode();
        cout << "| " << left << setw(15) << Client.Balance();    
    }

    
public:

    static void ShowClientsList()
    {
        if (!_CheckAccessRight(clsUser::enPermissions::pListClient))
        {
            return;
        }

        vector <clsBankClient> vClients = clsBankClient::GetClients();

        string Title = "\n\t\tClients List Screen";
        string SubTitle = "\n\t\t(" + to_string(vClients.size()) + ") Clients.";

        clsScreen::_DrawScreenHeader(Title, SubTitle);

        cout << "\n_____________________________________________________________________________________________________\n\n";
        cout << "| " << left << setw(18) << "AccountNumber";
        cout << "| " << left << setw(18) << "Client Name";
        cout << "| " << left << setw(15) << "Phone";
        cout << "| " << left << setw(18) << "Email";
        cout << "| " << left << setw(12) << "PinCode";
        cout << "| " << left << setw(15) << "Balance";
        cout << "\n_____________________________________________________________________________________________________\n\n";

        if (vClients.size() == 0)
        {
            cout << "\n\t\t\t\tNo clients available in the system.\n";
        }
        else
        {
            for (clsBankClient Client : vClients)
            {
                _PrintClientRecordLine(Client);
                cout << endl;
            }
        }

        cout << "\n_____________________________________________________________________________________________________\n";
    }

};