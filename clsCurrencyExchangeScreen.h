#pragma once

#include <iostream>
#include "clsScreen.h"
#include "clsListCurrenciesScreen.h"
#include "clsFindCurrencyScreen.h"
#include "clsUpdateCurrencyScreen.h"
#include "clsCurrencyCalculatorScreen.h"
#include "/home/yahya/C++ Library/clsInputValidate.h"

using namespace std;


class clsCurrencyExchangeScreen : protected clsScreen
{

private:

    enum enCurrencyMenuChoice {enListCurrencies=1, enFindCurrency=2, enUpdateRate=3, 
                                enCalculator=4};

    static void _BackToMenu()
    {
        cout << "\n\nPress any key to go back to Currency Exchange Menu... ";
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cin.get();
        ShowCurrencyExchangeMainScreen();    
    }
                                
    static int _ReadCurrencyMenuChoice()
    {
        cout << "\nChoose what do you want to do? [1 to 5]? ";
        int Choice = clsInputValidate::ReadIntNumberBetween(1, 5);
        return Choice;
    }

    static void _ShowListCurrenciesScreen()
    {
        clsListCurrenciesScreen::ShowCurreciesListScreen();
    }

    static void _ShowFindCurrencyScreen()
    {
        clsFindCurencyScreen::ShowFindCurrencyScreen();        
    }

    static void _ShowUpdateRateScreen()
    {
        clsUpdateCurrencyScreen::ShowUpdateCurrencyScreen();                
    }

    static void _ShowCurrencyCalculatorScreen()
    {
        clsCurrencyCalculatorScreen::ShowCurrencyCalculatorScreen();                
    }

    static void _ProcessCurrencyExchangeMenuChoice(enCurrencyMenuChoice Choice) 
    {
        switch (Choice)
        {
        case enCurrencyMenuChoice::enListCurrencies:
            _ClearScreen();
            _ShowListCurrenciesScreen();
            _BackToMenu();
            break;

        case enCurrencyMenuChoice::enFindCurrency:
            _ClearScreen();
            _ShowFindCurrencyScreen();
            _BackToMenu();
            break;
        
        case enCurrencyMenuChoice::enUpdateRate:
            _ClearScreen();
            _ShowUpdateRateScreen();
            _BackToMenu();
            break;

        case enCurrencyMenuChoice::enCalculator:
            _ClearScreen();
            _ShowCurrencyCalculatorScreen();
            _BackToMenu();
            break;
        }
    }



public:

    static void ShowCurrencyExchangeMainScreen()
    {
        _ClearScreen();

        _DrawScreenHeader("\nCurrency Exchange Main Screen");

        cout << "\n==========================================\n";
        cout << "\t   Currency Exchange Menu";
        cout << "\n==========================================\n";

        cout << "\t[1] List Currencies";
        cout << "\n\t[2] Find Currency";
        cout << "\n\t[3] Update Rate";
        cout << "\n\t[4] Currency Calculator";
        cout << "\n\t[5] Main Menu";
        cout << "\n==========================================\n";

        _ProcessCurrencyExchangeMenuChoice((enCurrencyMenuChoice)_ReadCurrencyMenuChoice());
    }

};