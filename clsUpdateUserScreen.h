#pragma once

#include <iostream>
#include "clsScreen.h"
#include "clsUser.h"
#include "/home/yahya/C++ Library/clsInputValidate.h"

using namespace std;


class clsUpdateUserScreen : protected clsScreen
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

    static int _ReadPermissionsToSet()
    {
        int Permission = 0;
        char Answer = 'n';

        cout << "\nDo you want to give full access? y/n? ";
        Answer = clsInputValidate::ReadChar("Enter a character. Try y/n : ");

        if (Answer == 'y' || Answer == 'Y')
        {
            return -1;
        }

        cout << "\nDo you want to give access to : ";
        
        cout << "\n\nShow Client List? y/n? ";
        Answer = clsInputValidate::ReadChar("Enter a character. Try y/n : ");

        if (Answer == 'y' || Answer == 'Y')
        {
            Permission += clsUser::enPermissions::pListClient;
        }


        cout << "\nAdd New Client? y/n? ";
        Answer = clsInputValidate::ReadChar("Enter a character. Try y/n : ");
        
        if (Answer == 'y' || Answer == 'Y')
        {
            Permission += clsUser::enPermissions::pAddClient;
        }


        cout << "\nDelete Client? y/n? ";
        Answer = clsInputValidate::ReadChar("Enter a character. Try y/n : ");
        
        if (Answer == 'y' || Answer == 'Y')
        {
            Permission += clsUser::enPermissions::pDeleteClient;
        }


        cout << "\nUpdate Client? y/n? ";
        Answer = clsInputValidate::ReadChar("Enter a character. Try y/n : ");
        
        if (Answer == 'y' || Answer == 'Y')
        {
            Permission += clsUser::enPermissions::pUpdateClient;
        }


        cout << "\nFind Client? y/n? ";
        Answer = clsInputValidate::ReadChar("Enter a character. Try y/n : ");
        
        if (Answer == 'y' || Answer == 'Y')
        {
            Permission += clsUser::enPermissions::pFindClient;
        }


        cout << "\nTransactions? y/n? ";
        Answer = clsInputValidate::ReadChar("Enter a character. Try y/n : ");
        
        if (Answer == 'y' || Answer == 'Y')
        {
            Permission += clsUser::enPermissions::pTransactions;
        }


        cout << "\nManage Users? y/n? ";
        Answer = clsInputValidate::ReadChar("Enter a character. Try y/n : ");
        
        if (Answer == 'y' || Answer == 'Y')
        {
            Permission += clsUser::enPermissions::pManageUsers;
        }

        cout << "\nView Login Registers? y/n? ";
        Answer = clsInputValidate::ReadChar("Enter a character. Try y/n : ");
        
        if (Answer == 'y' || Answer == 'Y')
        {
            Permission += clsUser::enPermissions::pViewLoginRegiter;
        }

        return Permission;
    }

    static void _ReadUserData(clsUser &User)
    {
        string FirstName = "";
        cout << "\nEnter FirstName: ";
        FirstName = clsInputValidate::ReadString();
        User.setFirstName(FirstName);

        string LastName = "";
        cout << "\nEnter LastName: ";
        LastName = clsInputValidate::ReadString();
        User.setLastName(LastName);

        string Email = "";
        cout << "\nEnter Email: ";
        Email = clsInputValidate::ReadString();
        User.setEmail(Email);

        string Phone = "";
        cout << "\nEnter Phone: ";
        Phone = clsInputValidate::ReadString();
        User.setPhone(Phone);

        string Password = "";
        cout << "\nEnter Password: ";
        Password = clsInputValidate::ReadString();
        User.setPassword(Password);

        int Permissions = 0;
        cout << "\nEnter Permissions: \n";
        Permissions = _ReadPermissionsToSet();
        User.setPermissions(Permissions);
    }


public:

    static void ShowUpdateUserScreen()
    {
        _DrawScreenHeader("\n\t\tUpdate Screen User");

        string UserName = "";

        cout << "\nPlease enter a username: ";
        UserName = clsInputValidate::ReadString();

        while (!clsUser::IsUserExist(UserName))
        {
            cout << "\n" << UserName << " does not exist. Enter a username: ";
            UserName = clsInputValidate::ReadString();
        }
        
        clsUser User = clsUser::Find(UserName);
        _PrintUser(User);

        char Answer = 'n';

        cout << "\nAre you sure you want to update " << UserName << "? y/n? ";
        Answer = clsInputValidate::ReadChar("Enter a character. Try y/n : ");

        if (Answer == 'y' || Answer == 'Y')
        {
            _ReadUserData(User);

            clsUser::enSaveResult Result = User.Save();

            switch (Result)
            {
            case clsUser::enSaveResult::enFailedEmptyObject:
                cout << "\nFailed to update. Empty user object";
                break;

            case clsUser::enSaveResult::enFailedUserExist:
                cout << "\nFailed to update. User already exists.";
                break;
            
            case clsUser::enSaveResult::enSucceeded:
                cout << "\nUser updated successfully.\n";
                _PrintUser(User);
                break;
            }
        }
    }


};