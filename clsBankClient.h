#pragma once
#include <iostream>
#include <string>
#include <vector>
#include <fstream>
#include "clsPerson.h"
#include "Global.h"
#include "/home/yahya/C++ Library/clsString.h"
#include "/home/yahya/C++ Library/clsDate.h"

using namespace std;


class clsBankClient : public clsPerson
{

private:

    enum enMode {emptyMode = 0, updateMode = 1, addNewMode = 2};
    enMode _Mode;

    string _AccountNumber;
    string _PinCode;
    float _Balance;
    bool _MarkedForDelete = false;

    static clsBankClient _ConvertLineToClientObject(string Line, string separator = "#//#")
    {
        vector <string> vClientData = clsString::splitString(Line, separator);

        return clsBankClient(enMode::updateMode, vClientData[0], vClientData[1], vClientData[2], 
            vClientData[3], vClientData[4], vClientData[5], stof(vClientData[6]));
    }

    static string _ConvertClientObjectToLine(clsBankClient Client, string separator = "#//#")
    {
        string Line = "";

        Line += Client.FirstName() + separator;
        Line += Client.LastName() + separator;
        Line += Client.Email() + separator;
        Line += Client.Phone() + separator;
        Line += Client.AccountNumber() + separator;
        Line += Client.PinCode() + separator;
        Line += to_string(Client.Balance());

        return Line;
    }

    static clsBankClient _GetEmptyClientObject()
    {
        return clsBankClient(enMode::emptyMode, "", "", "", "", "", "", 0);
    }

    static vector <clsBankClient> _LoadClientsToVector(string FileName)
    {
        vector <clsBankClient> vClients;
        
        fstream File;
        File.open(FileName, ios::in);

        if (File.is_open())
        {
            string Line = "";

            while (getline(File, Line))
            {
                clsBankClient Client = _ConvertLineToClientObject(Line, "#//#");
                vClients.push_back(Client);
            }
            
            File.close();
        }

        return vClients;
    }

    static void _WriteClientsDataToFile(string FileName, vector <clsBankClient> vClients)
    {
        fstream File;
        File.open(FileName, ios::out);

        if (File.is_open())
        {
            string Line = "";

            for (clsBankClient Client : vClients)
            {
                if (Client._MarkedForDelete == false)
                {
                    Line = _ConvertClientObjectToLine(Client);
                    File << Line << endl;
                }
            }
        }

        File.close();
    }

    static void _addDataLineToFile(string DataLine)
    {
        fstream File;
        File.open("Clients.txt", ios::app);

        if (File.is_open())
        {
            File << DataLine << endl;
            File.close();
        }
    }

    void _update()
    {
        vector <clsBankClient> vClients;
        vClients = _LoadClientsToVector("Clients.txt");

        for (clsBankClient &C : vClients)
        {
            if (C.AccountNumber() == AccountNumber())
            {
                C = *this;
                break;
            }
        }

        _WriteClientsDataToFile("Clients.txt", vClients);
    }

    void _addNew()
    {
        _addDataLineToFile(_ConvertClientObjectToLine(*this));
    }

    static string _GetTransferRecordLine(clsBankClient FromClient, clsBankClient ToClient, float Amount, string Separator = "#//#")
    {
        string LineRecord = "";

        LineRecord += clsDate::DateAndTimeToString() + Separator;
        LineRecord += FromClient._AccountNumber + Separator;
        LineRecord += ToClient._AccountNumber + Separator;
        LineRecord += to_string(Amount) + Separator;
        LineRecord += to_string(FromClient._Balance) + Separator;
        LineRecord += to_string(ToClient._Balance) + Separator;
        LineRecord += CurrentUser.UserName();

        return LineRecord;
    }

    static void _WriteTransferRecordToFile(clsBankClient FromClient, clsBankClient ToClient, float Amount)
    {
        fstream File;

        File.open("TransferLog.txt", ios::out | ios::app);

        if (File.is_open())
        {
            string LineRecord = _GetTransferRecordLine(FromClient, ToClient, Amount);

            File << LineRecord << endl;
            File.close();
        }
    }


public:

    clsBankClient(enMode Mode, string FirstName, string LastName, string Email, string Phone,
        string AccountNumber, string PinCode, float Balance) : clsPerson(FirstName, LastName, Email, Phone)
    {
        _Mode = Mode;
        _AccountNumber = AccountNumber;
        _PinCode = PinCode;
        _Balance = Balance;
    }

    bool MarkedForDelete()
    {
        return _MarkedForDelete;
    }

    void setAccountNumber(string AccountNumber)
    {
        _AccountNumber = AccountNumber;
    }

    string AccountNumber()
    {
        return _AccountNumber;
    }

    void setPinCode(string PinCode)
    {
        _PinCode = PinCode;
    }

    string PinCode()
    {
        return _PinCode;
    }

    void setBalance(float Balance)
    {
        _Balance = Balance;
    }

    float Balance()
    {
        return _Balance;
    }

    bool IsEmpty()
    {
        return (_Mode == enMode::emptyMode);
    }

    static clsBankClient Find(string AccountNumber)
    {
        fstream File;

        File.open("Clients.txt", ios::in);

        string Line;

        if (File.is_open())
        {
            while (getline(File, Line))
            {
                clsBankClient Client = _ConvertLineToClientObject(Line, "#//#");

                if (Client._AccountNumber == AccountNumber)
                {
                    File.close();
                    return Client;
                }
            }
        
        File.close();
        }

        return _GetEmptyClientObject();
    }

    static clsBankClient Find(string AccountNumber, string PinCode)
    {
        fstream File;

        File.open("Clients.txt", ios::in);

        string Line;

        if (File.is_open())
        {
            while (getline(File, Line))
            {
                clsBankClient Client = _ConvertLineToClientObject(Line, "#//#");

                if (Client._AccountNumber == AccountNumber && Client._PinCode == PinCode)
                {
                    File.close();
                    return Client;
                }
            }
        
        File.close();
        }

        return _GetEmptyClientObject();
    }

    static bool IsClientExist(string AccountNumber)
    {
        clsBankClient Client = clsBankClient::Find(AccountNumber);
        return (!Client.IsEmpty());
    }

    static clsBankClient GetAddNewClientObject(string AccountNumber)
    {
        return clsBankClient(enMode::addNewMode, "", "", "", "", AccountNumber, "", 0);
    }

    static vector <clsBankClient> GetClients()
    {
        return _LoadClientsToVector("Clients.txt");
    }

    static float GetTotalBalances()
    {
        vector <clsBankClient> vClients = _LoadClientsToVector("Clients.txt");

        float totalBalances = 0;

        for (clsBankClient Client : vClients)
        {
            totalBalances += Client._Balance;
        }

        return totalBalances;
    }

    enum enSaveResults {svFailedEmptyObject = 0, svSucceeded = 1, svFailedAccountNumberExists = 2};

    enSaveResults Save()
    {
        switch (_Mode)
        {
        case enMode::emptyMode:
            return enSaveResults::svFailedEmptyObject;
        
        case enMode::updateMode:
            _update();
            return enSaveResults::svSucceeded;

        case enMode::addNewMode:
            if (clsBankClient::IsClientExist(_AccountNumber))
            {
                return enSaveResults::svFailedAccountNumberExists;
            }
            else
            {
                _addNew();
                _Mode = enMode::updateMode;
                return enSaveResults::svSucceeded;
            }
        }
    }

    bool Delete()
    {
        vector <clsBankClient> vClients = _LoadClientsToVector("Clients.txt");

        for (clsBankClient &Client : vClients)
        {
            if (Client.AccountNumber() == AccountNumber())
            {
                Client._MarkedForDelete = true;
                break;
            }
        }

        *this = _GetEmptyClientObject();
        _WriteClientsDataToFile("Clients.txt", vClients);
        return true;
    }

    void Deposit(float Amount)
    {
        _Balance += Amount;
        Save();
    }

    bool Withdraw(float Amount)
    {
        if (Amount > _Balance)
        {
            return false;
        }
        else
        {
            _Balance -= Amount;
            Save();
            return true;
        }
    }

    enum enTransferResult {enSucceeded=1, enFailedAmount=2};

    enTransferResult Transfer(clsBankClient DestinationClient, float Amount)
    {
        if (Amount > _Balance)
        {
            return enTransferResult::enFailedAmount;
        }

        Withdraw(Amount);
        DestinationClient.Deposit(Amount);
        _WriteTransferRecordToFile(*this, DestinationClient, Amount);
        return enTransferResult::enSucceeded;
    }


};