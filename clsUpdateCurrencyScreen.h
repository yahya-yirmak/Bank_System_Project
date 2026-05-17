#pragma once

#include <iostream>
#include "clsScreen.h"
#include "clsCurrency.h"
#include "/home/yahya/C++ Library/clsInputValidate.h"
#include "/home/yahya/C++ Library/clsString.h"

using namespace std;



class clsUpdateCurrencyScreen : protected clsScreen
{

private:

    static void _PrintCurrencyCard(clsCurrency Currency)
    {
        cout << "\nCurrency Card: ";
        cout << "\n____________________________\n";
        cout << "\nCountry  : " << Currency.Country();
        cout << "\nCode     : " << Currency.CurrencyCode();
        cout << "\nName     : " << Currency.CurrencyName();
        cout << "\nRate/($) : " << Currency.Rate();
        cout << "\n____________________________\n";
    }


public:

    static void ShowUpdateCurrencyScreen()
    {
        _DrawScreenHeader("\n\tUpdate Currency Screen");

        string CurrencyCode = "";
        cout << "\nPlease enter Currency Code: ";
        CurrencyCode = clsInputValidate::ReadString();

        CurrencyCode = clsString::UpperString(CurrencyCode);

        clsCurrency Currency = clsCurrency::FindByCode(CurrencyCode);

        if (!Currency.IsEmpty())
        {
            _PrintCurrencyCard(Currency);

            char Answer = 'y';
            cout << "\nAre you sure you want to update the rate of this currency : y/n? ";
            Answer = clsInputValidate::ReadChar("Invalid Character. try y/n : ");
            
            if (Answer == 'y' || Answer == 'Y')
            {
                cout << "\nUpdate Currency Rate:";
                cout << "\n_____________________\n";
            
                float Rate;
                cout << "\nEnter New Rate: ";
                Rate = clsInputValidate::ReadFloatNumber();

                Currency.UpdateRate(Rate);

                cout << "\nCurrency Rate Updated successfully :-)\n";

                _PrintCurrencyCard(Currency);
            }
            else
            {
                cout << "\nUpdate Cancelled.";
            }
        }
    }


};