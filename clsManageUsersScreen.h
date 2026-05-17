#include <iostream>
#include "clsScreen.h"
#include "clsListUsersScreen.h"
#include "clsAddUsersScreen.h"
#include "clsDeleteUserScreen.h"
#include "clsUpdateUserScreen.h"
#include "clsFindUserScreen.h"
#include "/home/yahya/C++ Library/clsInputValidate.h"

using namespace std;



class clsManageUsersScreen : protected clsScreen
{

private:

    enum enManageUsersChoice {enListUser=1, enAddUser=2, enUpdateUser=3, enDeleteUser=4, 
                            enFindUser=5, enPermissions=6, enMainMenu=7};

    static void _BackToMenu()
    {
        cout << "\n\n\tPress any key to go back to Manage Users Menu...";
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cin.get();
        ShowManageUsersScreen();
    }

    static int _ReadManageUsersChoice()
    {
        int Choice;

        cout << "\nChoose what do you want to do? [1 to 7]? ";
        Choice = clsInputValidate::ReadIntNumberBetween(1, 7);

        return Choice;
    }

    static void _ShowListUsersScreen()
    {
        clsListUsersScreen::ShowUsersListScreen();
    }

    static void _ShowAddUserScreen()
    {
        clsAddUserScreen::ShowAddUserScreen();
    }

    static void _ShowUpdateUserScreen()
    {
        clsUpdateUserScreen::ShowUpdateUserScreen();
    }

    static void _ShowDeleteUserScreen()
    {
        clsDeleteUserScreen::ShowDeleteUserScreen();
    }

    static void _ShowFindUserScreen()
    {
        clsFindUserScreen::ShowFindUserScreen();
    }

    static void _ShowUserPermissionsScreen()
    {
        cout << "\nUser permissions will be here.";
    }

    static void _ProcessManageUsersMenuChoice(enManageUsersChoice Choice)
    {
        switch (Choice)
        {
        case enManageUsersChoice::enListUser:
            _ClearScreen();
            _ShowListUsersScreen();
            _BackToMenu();
            break;

        case enManageUsersChoice::enAddUser:
            _ClearScreen();
            _ShowAddUserScreen();
            _BackToMenu();
            break;
            
        case enManageUsersChoice::enUpdateUser:
            _ClearScreen();
            _ShowUpdateUserScreen();
            _BackToMenu();
            break;

        case enManageUsersChoice::enDeleteUser:
            _ClearScreen();
            _ShowDeleteUserScreen();
            _BackToMenu();
            break;

        case enManageUsersChoice::enFindUser:
            _ClearScreen();
            _ShowFindUserScreen();
            _BackToMenu();
            break;

        case enManageUsersChoice::enPermissions:
            _ClearScreen();
            _ShowUserPermissionsScreen();
            _BackToMenu();
            break;
        }
    }



public:

    static void ShowManageUsersScreen()
    {
        _ClearScreen();

        if (!_CheckAccessRight(clsUser::enPermissions::pManageUsers))
        {
            return;
        }

        _DrawScreenHeader("\n\tManage Users Screen");

        cout << "\n==========================================";
        cout << "\n\t  Manage Users Menu";
        cout << "\n==========================================";
        cout << "\n\t[1] List Users";
        cout << "\n\t[2] Add User";
        cout << "\n\t[3] Update User";
        cout << "\n\t[4] Delete User";
        cout << "\n\t[5] Find User";
        cout << "\n\t[6] User Permissions";
        cout << "\n\t[7] Main Menu";
        cout << "\n==========================================";

        _ProcessManageUsersMenuChoice((enManageUsersChoice)_ReadManageUsersChoice());
    }


};