#pragma once

#include <iostream>
#include "clsUser.h"
#include "clsScreen.h"
#include "Global.h"
#include "clsMainScreen.h"
#include "/home/yahya/C++ Library/clsInputValidate.h"

using namespace std;


class clsLoginScreen : protected clsScreen
{

private:

    static bool _Login()
    {
        string UserName = "";
        string Password = "";

        int FailedLoginCount = 0;
        bool FailedLogin = false;

        do
        {
            if (FailedLogin)
            {
                FailedLoginCount++;
                cout << "\nInvalid Username/Password.\n";
                cout << "\nYou have " << (3 - FailedLoginCount) << " trails to login.\n";
            }

            if (FailedLoginCount == 3)
            {
                cout << "\nYour are locked after 3 failed trails.";
                return false;
            }

            cout << "\nEnter Username: ";
            UserName = clsInputValidate::ReadString();

            cout << "Enter Password: ";
            Password = clsInputValidate::ReadString();

            CurrentUser = clsUser::Find(UserName, Password);
            
            FailedLogin = CurrentUser.IsEmpty();

        } while (FailedLogin);

        CurrentUser.RegisterLogin();
        clsMainScreen::ShowMainMenu();
        return true;
    } 


public:

    static bool ShowLoginScreen()
    {
        _DrawScreenHeader("\n\t\tLogin Screen");

        return _Login();
    }

};