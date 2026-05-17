#pragma once

#include <iostream>
#include "clsScreen.h"
#include "clsDepositScreen.h"
#include "clsWithdrawScreen.h"
#include "clsTotalBalancesScreen.h"
#include "clsTransferScreen.h"
#include "clsTransferLogScreen.h"
#include "/home/yahya/C++ Library/clsInputValidate.h"

using namespace std;

class clsTransactionsScreen : protected clsScreen
{

private:

    enum enTransactionChoice {enDeposit=1, enWithDraw=2, enTBalances=3, enTransfer=4, enShowLog=5, enMainMenu=6};

    static int _ReadTransactionChoice()
    {
        int Choice;

        cout << "\nChoose what do you want to do? [1 to 6]? ";
        Choice = clsInputValidate::ReadIntNumberBetween(1, 6);

        return Choice;
    }

    static void _BackToTransactionScreen()
    {
        cout << "\n\nPress <Enter> to go back to Transaction Menu...";
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cin.get();
        ShowTransactionsScreen();
    }

    static void _ShowDepositScreen()
    {
        clsDepositScreen::ShowDepositScreen();
    }

    static void _ShowWithDrawScreen()
    {
        clsWithdrawScreen::ShowWithdrawScreen();
    }

    static void _ShowTotalBalancesScreen()
    {
        clsTotalBalancesScreen::ShowTotalBalancesScreen();
    }

    static void _ShowTransferScreen()
    {
        clsTransferScreen::ShowTransferScreen();
    }

    static void _ShowTransferLogScreen()
    {
        clsTransferLogScreen::ShowTransferLogScreen();
    }

    static void _ProcessTransactionMenuOption(enTransactionChoice Choice)
    {
        switch (Choice)
        {
        case enTransactionChoice::enDeposit:
            _ClearScreen();
            _ShowDepositScreen();
            _BackToTransactionScreen();
            break;

        case enTransactionChoice::enWithDraw:
            _ClearScreen();
            _ShowWithDrawScreen();
            _BackToTransactionScreen();
            break;

        case enTransactionChoice::enTBalances:
            _ClearScreen();
            _ShowTotalBalancesScreen();
            _BackToTransactionScreen();
            break;

        case enTransactionChoice::enTransfer:
            _ClearScreen();
            _ShowTransferScreen();
            _BackToTransactionScreen();
            break;

        case enTransactionChoice::enShowLog:
            _ClearScreen();
            _ShowTransferLogScreen();
            _BackToTransactionScreen();
            break;
        }
    }


public:

    static void ShowTransactionsScreen()
    {
        if (!_CheckAccessRight(clsUser::enPermissions::pTransactions))
        {
            return;
        }

        _ClearScreen();

        _DrawScreenHeader("\n\tTransactions Screen");

        cout << "\n==========================================\n";
        cout << "\t\tTransactions Menu";
        cout << "\n==========================================\n";

        cout << "\t[1] Deposit";
        cout << "\n\t[2] WithDraw";
        cout << "\n\t[3] Total Balances";
        cout << "\n\t[4] Make Transfer";
        cout << "\n\t[5] Transfer Log";
        cout << "\n\t[6] Main Menu";
        cout << "\n==========================================\n";

        _ProcessTransactionMenuOption((enTransactionChoice)_ReadTransactionChoice());
    }


};