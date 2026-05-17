#pragma once

#include <iostream>
#include "clsScreen.h"
#include "clsUser.h"
#include "/home/yahya/C++ Library/clsInputValidate.h"

using namespace std;



class clsFindUserScreen : protected clsScreen
{

private:

    static void _PrintUser(clsUser User)
    {
        cout << "\n\t   User Card:";
        cout << "\n--------------------------------";
        cout << "\nFirstName   : " << User.FirstName();
        cout << "\nLastName    : " << User.LastName();
        cout << "\nEmail       : " << User.Email();
        cout << "\nPhone       : " << User.Phone();
        cout << "\nUserName    : " << User.UserName();
        cout << "\nPassword    : " << User.Password();
        cout << "\nPermissions : " << User.Permissions();
        cout << "\n--------------------------------";
    }


public:

    static void ShowFindUserScreen()
    {
        _DrawScreenHeader("\n\t\tFind User Screen");

        string UserName = "";

        cout << "\nPlease enter username: ";
        UserName = clsInputValidate::ReadString();

        while (!clsUser::IsUserExist(UserName))
        {
            cout << "\n" << UserName << " does not exist. Enter username: ";
            UserName = clsInputValidate::ReadString();
        }
        
        clsUser User = clsUser::Find(UserName);
        _PrintUser(User);
    }

    
};