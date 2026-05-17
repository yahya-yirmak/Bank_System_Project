#pragma once

#include <iostream>
#include "clsUser.h"
#include "Global.h"
#include "/home/yahya/C++ Library/clsDate.h"

using namespace std;



class clsScreen
{

protected:

    static void _DrawScreenHeader(string Title, string SubTitle = "")
    {
        cout << "\n------------------------------------------";
        cout << Title;

        if (SubTitle != "")
        {
            cout << SubTitle;
        }

        cout << "\n------------------------------------------\n";

        cout << "\nUser: " << CurrentUser.UserName();
        cout << "\nDate: " << clsDate::DateToString(clsDate());
        cout << "\n";
    }

    static void _ClearScreen()
    {
        cout << "\033[2J\033[H";
    }

    static bool _CheckAccessRight(clsUser::enPermissions Permission)
    {
        if (!CurrentUser.CheckAccessPermission(Permission))
        {
            _DrawScreenHeader("\n    Access Denied! Contact Your Admin.");
            return false;
        }
        else
        {
            return true;
        }
    }

};