#include <iostream>
#include "clsUser.h"
#include "clsScreen.h"
#include "/home/yahya/C++ Library/clsInputValidate.h"

using namespace std;



class clsAddUserScreen : protected clsScreen
{

private:

    static void _ReadUserData(clsUser &User)
    {
        string FirstName = "";
        cout << "\nEnter First Name: ";
        cin >> FirstName;
        User.setFirstName(FirstName);

        string LastName = "";
        cout << "\nEnter Last Name: ";
        cin >> LastName;
        User.setLastName(LastName);

        string Email = "";
        cout << "\nEnter Email: ";
        cin >> Email;
        User.setEmail(Email);

        string Phone = "";
        cout << "\nEnter Phone: ";
        cin >> Phone;
        User.setPhone(Phone);

        string Password = "";
        cout << "\nEnter Password: ";
        cin >> Password;
        User.setPassword(Password);

        int Permissions = 0;
        cout << "\nEnter permissions: ";
        Permissions = _ReadPermissionsToSet();
        User.setPermissions(Permissions);
    }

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


public:

    static void ShowAddUserScreen()
    {
        _DrawScreenHeader("\n\t\t Add User Screen");

        string UserName = "";

        cout << "\nPlease enter username: ";
        UserName = clsInputValidate::ReadString();

        while (clsUser::IsUserExist(UserName))
        {
            cout << "\n" << UserName << " already exists. Enter again: ";
            UserName = clsInputValidate::ReadString();
        }

        clsUser User = clsUser::GetAddNewUser(UserName);
        _ReadUserData(User);

        clsUser::enSaveResult Result = User.Save();

        switch (Result)
        {
        case clsUser::enSaveResult::enSucceeded:
            cout << "\n[" << User.UserName() << "] added successfully.\n";
            _PrintUser(User);
            break;

        case clsUser::enSaveResult::enFailedEmptyObject:
            cout << "\nFailed to add. Empty Object!";
            break;
        
        case clsUser::enSaveResult::enFailedUserExist:
            cout << "\nFailed to add. User already exists.";
            break;
        }
    }



};