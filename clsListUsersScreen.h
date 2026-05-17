#pragma once

#include <iostream>
#include <iomanip>
#include "clsScreen.h"
#include "clsUser.h"

using namespace std;


class clsListUsersScreen : protected clsScreen
{

private:

    static void _PrintUserRecordLine(clsUser User)
    {
        cout << "| " << left << setw(18) << User.UserName();
        cout << "| " << left << setw(18) << User.Password();
        cout << "| " << left << setw(15) << User.Permissions();   
    }


public:

    static void ShowUsersListScreen()
    {
        vector <clsUser> vUsers = clsUser::GetUsers();

        string Title = "\n\t\tUsers List Screen";
        string SubTitle = "\n\t\t   (" + to_string(vUsers.size()) + ") Users.";

        clsScreen::_DrawScreenHeader(Title, SubTitle);

        cout << "\n_____________________________________________________________________________________________________\n\n";
        cout << "| " << left << setw(18) << "Username";
        cout << "| " << left << setw(18) << "Password";
        cout << "| " << left << setw(15) << "Permissions";
        cout << "\n_____________________________________________________________________________________________________\n\n";

        if (vUsers.size() == 0)
        {
            cout << "\n\t\t\t\tNo Users available in the system.\n";
        }
        else
        {
            for (clsUser User : vUsers)
            {
                _PrintUserRecordLine(User);
                cout << endl;
            }
        }

        cout << "\n_____________________________________________________________________________________________________\n";
    }


};