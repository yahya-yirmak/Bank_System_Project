#pragma once

#include <iostream>
#include "clsScreen.h"
#include "clsCurrency.h"
#include "/home/yahya/C++ Library/clsInputValidate.h"
#include "/home/yahya/C++ Library/clsString.h"

using namespace std;



class clsFindCurencyScreen : protected clsScreen
{

private:

    enum enFindOption {enCode=1, enCountry=2};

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

    static int _ReadFindCurrencyOption()
    {
        int FindOption;

        cout << "\nFind By: [1] Code or [2] Country ? ";
        FindOption = clsInputValidate::ReadIntNumberBetween(1, 2);

        return FindOption;
    }

    static void _FindCurrencyByCode()
    {
        string Code = "";

        cout << "\nPlease enter CurrencyCode: ";
        Code = clsInputValidate::ReadString();

        Code = clsString::UpperString(Code);

        clsCurrency Currency = clsCurrency::FindByCode(Code);

        if (Currency.IsEmpty())
        {
            cout << "\nCurrency Not Found.";
        }
        else
        {
            cout << "\nCurrency Found :-)\n";
            _PrintCurrencyCard(Currency);
        }
    }

    static void _FindCurrencyByCountry()
    {
        string Country = "";

        cout << "\nPlease enter Country Name: ";
        Country = clsInputValidate::ReadString();

        Country = clsString::CapitalizeEachWord(Country);

        clsCurrency Currency = clsCurrency::FindByCountry(Country);

        if (Currency.IsEmpty())
        {
            cout << "\nCurrency Not Found.";
        }
        else
        {
            cout << "\nCurrency Found :-)\n";
            _PrintCurrencyCard(Currency);
        }
    }

    static void _ProcessFindCurrencyOption(enFindOption Option)
    {
        switch (Option)
        {
        case enFindOption::enCode:
            _FindCurrencyByCode();
            break;
        
        case enFindOption::enCountry:
            _FindCurrencyByCountry();
            break;
        }
    }

public:

    static void ShowFindCurrencyScreen()
    {
        _DrawScreenHeader("\n\tFind Currency Screen");

        _ProcessFindCurrencyOption((enFindOption)_ReadFindCurrencyOption());
    }


};