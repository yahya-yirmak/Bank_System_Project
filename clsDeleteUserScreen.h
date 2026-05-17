#pragma once

#include <iostream>
#include "clsUser.h"
#include "clsScreen.h"
#include "/home/yahya/C++ Library/clsInputValidate.h"

using namespace std;



class clsDeleteUserScreen : protected clsScreen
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

    static void ShowDeleteUserScreen()
    {
        _DrawScreenHeader("\n\t\tDelete User Screen");

        string UserName = "";

        cout << "\nEnter Username: ";
        UserName = clsInputValidate::ReadString();

        if (clsUser::IsUserExist(UserName))
        {
            clsUser User = clsUser::Find(UserName);
            _PrintUser(User);

            char Answer = 'n';

            cout << "\nAre you sure you want to perform Delete? y/n? ";
            Answer = clsInputValidate::ReadChar("Enter character. Try y/n: ");
            
            if (Answer == 'y' || Answer == 'Y')
            {
                bool Result = User.Delete();

                if (Result)
                {
                    cout << "\nUser Deleted successfully\n.";
                    _PrintUser(User);
                }
                else
                {
                    cout << "\nError! Failed to delete.";
                }
            }
        }
        else
        {
            cout << "\n" << UserName << " does not exist.";
        }
    }



};