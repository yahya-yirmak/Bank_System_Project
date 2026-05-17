#pragma once

#include <iostream>
#include "clsScreen.h"
#include "clsListClientsScreen.h"
#include "clsAddNewClientScreen.h"
#include "clsDeleteClientScreen.h"
#include "clsUpdateClientScreen.h"
#include "clsFindClientScreen.h"
#include "clsTransactionsScreen.h"
#include "clsManageUsersScreen.h"
#include "clsLoginRegisterScreen.h"
#include "clsCurrencyExchangeScreen.h"
#include "/home/yahya/C++ Library/clsInputValidate.h"
#include "/home/yahya/C++ Library/clsString.h"
#include "Global.h"

using namespace std;



class clsMainScreen : protected clsScreen
{

private:

    enum enMainMenuOption {enList=1, enAdd=2, enDelete=3, enUpdate=4, enFind=5, enTransactions=6,
                            enManageUsers=7, enLoginRegister=8, enCurrencyExchange=9, enLogout=10};

    static void _BackToMainMenu()
    {
        cout << "\n\nPress any key to go back to Main Menu... ";
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cin.get();
        ShowMainMenu();
    }

    static int _ReadMainMenuOption()
    {
        cout << "Choose what do you want to do? [1 to 10]? ";

        int Choice = clsInputValidate::ReadIntNumberBetween(1, 10, "Number out of range! Try again: ");

        return Choice;
    }

    static void _ShowListClientsScreen()
    {
        clsListClientScreen::ShowClientsList();
    }
    
    static void _ShowAddClientScreen()
    {
        clsAddNewClientScreen::ShowAddNewClientScreen();
    }

    static void _ShowDeleteClientScreen()
    {
        clsDeleteClientScreen::ShowDeleteClientScreen();
    }

    static void _ShowUpdateClientScreen()
    {
        clsUpdateClientScreen::ShowUpdateClientScreen();
    }

    static void _ShowFindClientScreen()
    {
        clsFindClientScreen::ShowFindClientScreen();
    }

    static void _ShowTransactionsMenuScreen()
    {
        clsTransactionsScreen::ShowTransactionsScreen();
    }

    static void _ShowManageUsersMenuScreen()
    {
        clsManageUsersScreen::ShowManageUsersScreen();
    }

    static void _ShowLoginRegisterScreen()
    {
        clsLoginRegisterScreen::ShowLoginRegisterScreen();
    }

    static void _ShowCurrencyExchangeScreen()
    {
        clsCurrencyExchangeScreen::ShowCurrencyExchangeMainScreen();
    }

    static void _ShowLogoutScreen()
    {
        CurrentUser = clsUser::Find("", "");
    }

    static void _ProcessMainMenuOption(enMainMenuOption Choice)
    {
        switch (Choice)
        {
        case enMainMenuOption::enList:
            _ClearScreen();
            _ShowListClientsScreen();
            _BackToMainMenu();
            break;

        case enMainMenuOption::enAdd:
            _ClearScreen();
            _ShowAddClientScreen();
            _BackToMainMenu();
            break;

        case enMainMenuOption::enDelete:
            _ClearScreen();
            _ShowDeleteClientScreen();
            _BackToMainMenu();
            break;

        case enMainMenuOption::enUpdate:
            _ClearScreen();
            _ShowUpdateClientScreen();
            _BackToMainMenu();
            break;

        case enMainMenuOption::enFind:
            _ClearScreen();
            _ShowFindClientScreen();
            _BackToMainMenu();
            break;
        
        case enMainMenuOption::enTransactions:
            _ClearScreen();
            _ShowTransactionsMenuScreen();
            _BackToMainMenu();
            break;

        case enMainMenuOption::enManageUsers:
            _ClearScreen();
            _ShowManageUsersMenuScreen();
            _BackToMainMenu();
            break;

        case enMainMenuOption::enLoginRegister:
            _ClearScreen();
            _ShowLoginRegisterScreen();
            _BackToMainMenu();
            break;

        case enMainMenuOption::enCurrencyExchange:
            _ClearScreen();
            _ShowCurrencyExchangeScreen();
            _BackToMainMenu();
            break;

        case enMainMenuOption::enLogout:
            _ClearScreen();
            _ShowLogoutScreen();
            break;
        }
    }


public:

    static void ShowMainMenu()
    {
        _ClearScreen();

        clsScreen::_DrawScreenHeader("\n\t\tMain Menu Screen");

        cout << "\n==========================================\n";
        cout << "\t\tMain Menu";
        cout << "\n==========================================\n";

        cout << "\t[1] Show Client List";
        cout << "\n\t[2] Add New Client";
        cout << "\n\t[3] Delete Client";
        cout << "\n\t[4] Update Client Info";
        cout << "\n\t[5] Find Client";
        cout << "\n\t[6] Transactions";
        cout << "\n\t[7] Manage Users";
        cout << "\n\t[8] Login Register";
        cout << "\n\t[9] Currency Exchange";
        cout << "\n\t[10] Logout";
        cout << "\n==========================================\n";

        _ProcessMainMenuOption((enMainMenuOption)_ReadMainMenuOption());

    }

};