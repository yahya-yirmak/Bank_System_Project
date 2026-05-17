#pragma once

#include <iostream>
#include "clsScreen.h"
#include "clsCurrency.h"
#include "/home/yahya/C++ Library/clsInputValidate.h"
#include "/home/yahya/C++ Library/clsString.h"

using namespace std;



class clsCurrencyCalculatorScreen : protected clsScreen
{

private:

    static string _ReadCurrency(string Msg)
    {
        string CurrencyCode = "";

        cout << Msg;
        CurrencyCode = clsInputValidate::ReadString();
        CurrencyCode = clsString::UpperString(CurrencyCode);

        clsCurrency Currency = clsCurrency::FindByCode(CurrencyCode);

        while (Currency.IsEmpty())
        {
            cout << "\nCurrency Code does not exist. Enter again: ";

            CurrencyCode = clsInputValidate::ReadString();
            CurrencyCode = clsString::UpperString(CurrencyCode);

            Currency = clsCurrency::FindByCode(CurrencyCode);
        }
        
        return CurrencyCode;
    }

    static float _ReadAmount()
    {
        float Amount = 0;

        cout << "\nEnter Amount to Exchange: ";
        Amount = clsInputValidate::ReadFloatNumber();

        return Amount;
    }

    static void _PrintCurrencyCard(clsCurrency Currency)
    {
        cout << "\n_____________________________\n";
        cout << "\nCountry   : " << Currency.Country();
        cout << "\nCode      : " << Currency.CurrencyCode();
        cout << "\nName      : " << Currency.CurrencyName();
        cout << "\nRate(1$)  : " << Currency.Rate();
        cout << "\n_____________________________\n";
    }

    static void _ProcessConverting(clsCurrency FromCurrency, clsCurrency ToCurrency, float Amount)
    {
        if (FromCurrency.CurrencyCode() == ToCurrency.CurrencyCode())
        {
            cout << "\nConvert From:";
            _PrintCurrencyCard(FromCurrency);
            cout << "\n" << Amount << " " << FromCurrency.CurrencyCode() << " = " << Amount << " " << ToCurrency.CurrencyCode() << endl;
            return;
        }

        if (FromCurrency.CurrencyCode() == "USD" && ToCurrency.CurrencyCode() != "USD")
        {
            cout << "\nConvert From USD To:";
            _PrintCurrencyCard(ToCurrency);
            cout << "\n" << Amount << " USD = " << (Amount * ToCurrency.Rate()) << " " << ToCurrency.CurrencyCode() << endl;

        }
        else if (FromCurrency.CurrencyCode() != "USD" && ToCurrency.CurrencyCode() == "USD")
        {
            cout << "\nConvert From:";
            _PrintCurrencyCard(FromCurrency);
            cout << "\n" << Amount << " " << FromCurrency.CurrencyCode() << " = " << (Amount / FromCurrency.Rate()) << " USD" << endl;
        }
        else if (FromCurrency.CurrencyCode() != "USD" && ToCurrency.CurrencyCode() != "USD")
        {
            cout << "\nConvert From:";
            _PrintCurrencyCard(FromCurrency);
            float Result = Amount / FromCurrency.Rate();
            cout << "\n" << Amount << " " << FromCurrency.CurrencyCode() << " = " << (Result) << " USD" << endl;
            
            cout << "\nConvert From USD To:";
            _PrintCurrencyCard(ToCurrency);
            cout << "\n" << Amount << " " << FromCurrency.CurrencyCode() << " = " << (Result * ToCurrency.Rate()) << " USD";
        }

    }



public:

    static void ShowCurrencyCalculatorScreen()
    {
        _DrawScreenHeader("\n\tCurrency Calculator Screen");

        string FromCurrency = _ReadCurrency("\nPlease enter Currency1 Code: ");
        string ToCurrency = _ReadCurrency("\nPlease enter Currency2 Code: ");

        float Amount = _ReadAmount();

        clsCurrency FromCurrencyObject = clsCurrency::FindByCode(FromCurrency);
        clsCurrency ToCurrencyObject = clsCurrency::FindByCode(ToCurrency);

        _ProcessConverting(FromCurrencyObject, ToCurrencyObject, Amount);
    }


};