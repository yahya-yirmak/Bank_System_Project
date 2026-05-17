#pragma once

#include <iostream>
#include <iomanip>
#include "clsScreen.h"
#include "clsCurrency.h"

using namespace std;



class clsListCurrenciesScreen : protected clsScreen
{

private:

    static void _PrintCurrencyRecord(clsCurrency Currency)
    {
        cout << "| " << setw(33) << left << Currency.Country();
        cout << "| " << setw(6) << left << Currency.CurrencyCode();
        cout << "| " << setw(33) << left << Currency.CurrencyName();
        cout << "| " << setw(10) << left << Currency.Rate();
    }

    
public:

    static void ShowCurreciesListScreen()
    {
        vector <clsCurrency> vCurrencies = clsCurrency::GetCurreciesList();

        string Title = "\n\t  Currencies List Screen";
        string SubTitle = "\n\t     " + to_string(vCurrencies.size()) + " Currency(s)";

        _DrawScreenHeader(Title, SubTitle);

        cout << "\n________________________________________________________________________________________\n\n";
        cout << setw(35) << left << "| Country";
        cout << setw(8) << left << "| Code";
        cout << setw(35) << left << "| Currency Name";
        cout << setw(12) << left << "| Rate/(1$)";
        cout << "\n________________________________________________________________________________________\n\n";

        if (vCurrencies.size() == 0)
        {
            cout << "\n\tNo currencies are available in the system.\n";
        }
        else
        {
            for (clsCurrency Currency : vCurrencies)
            {
                _PrintCurrencyRecord(Currency);
                cout << endl;
            }
        }

        cout << "\n________________________________________________________________________________________\n";

    }


};