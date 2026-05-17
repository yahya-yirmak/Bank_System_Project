#pragma once

#include <iostream>
#include <fstream>
#include <vector>
#include "clsScreen.h"
#include "/home/yahya/C++ Library/clsString.h"
#include "/home/yahya/C++ Library/clsDate.h"
#include "/home/yahya/C++ Library/clsInputValidate.h"

using namespace std;


class clsTransferLogScreen : protected clsScreen
{

private:

    struct stDataLog
    {
        string DateTime;
        string sAccount;
        string dAccount;
        float Amount;
        float sBalance;
        float dBalance;
        string User;
    };

    static stDataLog _ConvertLogLineToStruct(string LogLine)
    {
        vector <string> DataChunks = clsString::splitString(LogLine, "#//#");

        stDataLog Log;

        Log.DateTime = DataChunks[0];
        Log.sAccount = DataChunks[1];
        Log.dAccount = DataChunks[2];
        Log.Amount = stof(DataChunks[3]);
        Log.sBalance = stof(DataChunks[4]);
        Log.dBalance = stof(DataChunks[5]);
        Log.User = DataChunks[6];

        return Log;
    }

    static vector <stDataLog> _LoadLogRecordsToVector()
    {
        vector <stDataLog> vLogRecords;

        fstream File;

        File.open("TransferLog.txt", ios::in);

        if (File.is_open())
        {
            string Line = "";

            while (getline(File, Line))
            {
                stDataLog Log = _ConvertLogLineToStruct(Line);
                vLogRecords.push_back(Log);
            }
            
            File.close();
        }

        return vLogRecords;
    }

    static void _PrintLogRecord(stDataLog Record)
    {
        cout << "| " << setw(20) << left << Record.DateTime;
        cout << "| " << setw(11) << left << Record.sAccount;
        cout << "| " << setw(11) << left << Record.dAccount;
        cout << "| " << setw(11) << left << Record.Amount;
        cout << "| " << setw(13) << left << Record.sBalance;
        cout << "| " << setw(13) << left << Record.dBalance;
        cout << "| " << setw(13) << left << Record.User;
    }

public:

    static void ShowTransferLogScreen()
    {
        _ClearScreen();

        vector <stDataLog> vLogRecords = _LoadLogRecordsToVector();

        string Title = "\n\t   Transfer Log Screen";
        string SubTitle = "\n\t      (" + to_string(vLogRecords.size()) + ") Record(s)";

        _DrawScreenHeader(Title, SubTitle);

        cout << "\n___________________________________________________________________________________________________\n\n";
        cout << setw(22) << left << "| Date/Time";
        cout << setw(13) << left << "| s.Account";
        cout << setw(13) << left << "| d.Account";
        cout << setw(13) << left << "| Amount";
        cout << setw(15) << left << "| s.Balance";
        cout << setw(15) << left << "| d.Balance";
        cout << setw(15) << left << "| User";
        cout << "\n___________________________________________________________________________________________________\n\n";
        
        if (vLogRecords.size() == 0)
        {
            cout << "\n\n\t\tNo Logs available in the system.\n";
        }
        else
        {
            for (stDataLog Record : vLogRecords)
            {
                _PrintLogRecord(Record);
                cout << endl;
            }
        }
        
        cout << "\n___________________________________________________________________________________________________\n";

    }


};