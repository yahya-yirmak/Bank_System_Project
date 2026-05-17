#pragma once

#include <iostream>
#include <fstream>
#include <iomanip>
#include "clsScreen.h"
#include "clsUser.h"
#include "/home/yahya/C++ Library/clsString.h"
#include "/home/yahya/C++ Library/clsUtil.h"

using namespace std;



class clsLoginRegisterScreen : protected clsScreen
{

private:

    static void _PrintLoginRecord(string Record)
    {
        vector <string> RecordData = clsString::splitString(Record, "#//#");

        cout << "| " << left << setw(25) << RecordData[1];
        cout << "| " << left << setw(15) << RecordData[0];
        cout << "| " << left << setw(15) << clsUtil::DecryptText(RecordData[2]);
        cout << "| " << left << setw(18) << RecordData[3];
    }

    static vector <string> _LoadLoginRecordsToVector()
    {
        vector <string> vLoginRecords;

        fstream File;

        File.open("RegisterLogin.txt", ios::in);

        if (File.is_open())
        {
            string Line = "";

            while (getline(File, Line))
            {
                vLoginRecords.push_back(Line);
            }

            File.close();
        }

        return vLoginRecords;
    }


public:

    static void ShowLoginRegisterScreen()
    {
        if (!_CheckAccessRight(clsUser::enPermissions::pViewLoginRegiter))
        {
            return;
        }

        static vector <string> LoginRecords = _LoadLoginRecordsToVector();

        string Title = "\n\t\tLogin Register Screen";
        string SubTitle = "\n\t   (" + to_string(LoginRecords.size()) + ") Records(s)";

        _DrawScreenHeader(Title, SubTitle);

        cout << "\n____________________________________________________________________________\n\n";
        cout << setw(27) << left << "| Date/Time";
        cout << setw(17) << left << "| Username";
        cout << setw(17) << left << "| Password";
        cout << setw(20) << left << "| Permissions";
        cout << "\n____________________________________________________________________________\n\n";

        for (string Record : LoginRecords)
        {
            _PrintLoginRecord(Record);
            cout << endl;
        }

        cout << "\n____________________________________________________________________________\n\n";
    }



};