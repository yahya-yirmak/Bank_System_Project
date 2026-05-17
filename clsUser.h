#pragma once

#include <iostream>
#include <vector>
#include <fstream>
#include "clsPerson.h"
#include "/home/yahya/C++ Library/clsString.h"
#include "/home/yahya/C++ Library/clsDate.h"
#include "/home/yahya/C++ Library/clsUtil.h"

using namespace std;


class clsUser : public clsPerson
{

private:

    enum enMode {enEmptyMode=1, enUpdateMode=2, enAddNewMode=3};

    enMode _Mode;
    string _UserName;
    string _Password;
    int _Permissions;
    bool _MarkedForDelete = false;


    static clsUser _ConvertLineToUserObject(string Line)
    {
        vector <string> vUserData = clsString::splitString(Line, "#//#");

        return clsUser(enMode::enUpdateMode, vUserData[0], vUserData[1], vUserData[2], vUserData[3], 
            vUserData[4], clsUtil::DecryptText(vUserData[5]), stoi(vUserData[6]));
    }

    static string _ConvertUserObjectToLine(clsUser User, string Separator = "#//#")
    {
        string Line = "";

        Line += User.FirstName() + Separator;
        Line += User.LastName() + Separator;
        Line += User.Email() + Separator;
        Line += User.Phone() + Separator;
        Line += User.UserName() + Separator;
        Line += clsUtil::EncryptText(User.Password()) + Separator;
        Line += to_string(User.Permissions());

        return Line;
    }

    static vector <clsUser> _LoadUsersFromFileToVector()
    {
        vector <clsUser> vUsers;

        fstream File;

        File.open("Users.txt", ios::in);

        if (File.is_open())
        {
            string Line = "";

            while (getline(File, Line))
            {
                clsUser User = _ConvertLineToUserObject(Line);
                vUsers.push_back(User);
            }
            
            File.close();
        }

        return vUsers;
    }

    static clsUser _GetEmptyUserObject()
    {
        return clsUser(enMode::enEmptyMode, "", "", "", "", "", "", 0);
    }

    static void _WriteUsersToFile(vector <clsUser> Users)
    {
        fstream File;

        File.open("Users.txt", ios::out);

        if (File.is_open())
        {
            string Line = "";

            for (clsUser User : Users)
            {
                if (User._MarkedForDelete == false)
                {
                    Line = _ConvertUserObjectToLine(User);
                    File << Line << "\n";
                }
            }

            File.close();
        }
    }

    static void _AddDataLineToFile(string Line)
    {
        fstream File;

        File.open("Users.txt", ios::out | ios::app);

        if (File.is_open())
        {
            File << Line << endl;
            File.close();
        }
    }

    void _Update()
    {
        vector <clsUser> vUsers = _LoadUsersFromFileToVector();

        for (clsUser &User : vUsers)
        {
            if (User._UserName == _UserName)
            {
                User = *this;
                break;
            }
        }

        _WriteUsersToFile(vUsers);
    }

    void _AddNew()
    {
        _AddDataLineToFile(_ConvertUserObjectToLine(*this));
    }

    static string _PrepareLoginRecord(clsUser User, string Separator = "#//#")
    {
        string LoginRecord = "";

        LoginRecord += User.UserName() + Separator;
        LoginRecord += clsDate::DateAndTimeToString() + Separator;
        LoginRecord += clsUtil::EncryptText(User.Password()) + Separator;
        LoginRecord += to_string(User.Permissions());

        return LoginRecord;
    }


public:

    enum enPermissions {pAll=-1, pListClient=1, pAddClient=2, pDeleteClient=4, pUpdateClient=8,
            pFindClient=16, pTransactions=32, pManageUsers=64, pViewLoginRegiter=128};

    clsUser(enMode Mode, string FirstName, string LastName, string Email, string Phone, string UserName,
        string Password, int Permissions) : clsPerson(FirstName, LastName, Email, Phone)
    {
        _Mode = Mode;
        _UserName = UserName;
        _Password = Password;
        _Permissions = Permissions;
    }

    void setUserName(string UserName)
    {
        _UserName = UserName;
    }

    string UserName()
    {
        return _UserName;
    }

    void setPassword(string Password)
    {
        _Password = Password;
    }

    string Password()
    {
        return _Password;
    }

    void setPermissions(int Permissions)
    {
        _Permissions = Permissions;
    }

    int Permissions()
    {
        return _Permissions;
    }

    bool IsEmpty()
    {
        return (_Mode == enMode::enEmptyMode);
    }

    static clsUser Find(string UserName)
    {
        vector <clsUser> vUsers = _LoadUsersFromFileToVector();

        for (clsUser User : vUsers)
        {
            if (User._UserName == UserName)
            {
                return User;
            }
        }

        return _GetEmptyUserObject();
    }

    static clsUser Find(string UserName, string Password)
    {
        vector <clsUser> vUsers = _LoadUsersFromFileToVector();

        for (clsUser User : vUsers)
        {
            if (User._UserName == UserName && User._Password == Password)
            {
                return User;
            }
        }

        return _GetEmptyUserObject();        
    }

    static bool IsUserExist(string UserName)
    {
        clsUser User = clsUser::Find(UserName);
        return (!User.IsEmpty());
    }

    static clsUser GetAddNewUser(string UserName)
    {
        return clsUser(enMode::enAddNewMode, "", "", "", "", UserName, "", 0);
    }

    static vector <clsUser> GetUsers()
    {
        return _LoadUsersFromFileToVector();
    }

    enum enSaveResult {enSucceeded=1, enFailedEmptyObject=2, enFailedUserExist=3};

    enSaveResult Save()
    {
        switch (_Mode)
        {
        case enMode::enEmptyMode:
            if (IsEmpty())
            {
                return enSaveResult::enFailedEmptyObject;
            }

        case enMode::enUpdateMode:
            _Update();
            return enSaveResult::enSucceeded;
        

        case enMode::enAddNewMode:
            if (clsUser::IsUserExist(_UserName))
            {
                return enSaveResult::enFailedUserExist;
            }
            else
            {
                _AddNew();
                _Mode = enMode::enUpdateMode;
                return enSaveResult::enSucceeded;
            }
        }
    }

    bool Delete()
    {
        vector <clsUser> vUsers = _LoadUsersFromFileToVector();

        for (clsUser &User : vUsers)
        {
            if (User._UserName == _UserName)
            {
                User._MarkedForDelete = true;
                break;
            }
        }

        _WriteUsersToFile(vUsers);
        *this = _GetEmptyUserObject();
        return true;
    }

    bool CheckAccessPermission(enPermissions Permission)
    {
        if (_Permissions == enPermissions::pAll)
        {
            return true;
        }

        if ((Permission & _Permissions) == Permission)
        {
            return true;
        }
        else
        {
            return false;
        }
    }

    void RegisterLogin()
    {
        string DataLine = _PrepareLoginRecord(*this);

        fstream File;

        File.open("RegisterLogin.txt", ios::out | ios::app);

        if (File.is_open())
        {
            File << DataLine << endl;
            File.close();
        }
    }

};