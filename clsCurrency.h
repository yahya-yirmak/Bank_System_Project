#pragma once

#include <iostream>
#include <vector>
#include <fstream>
#include "/home/yahya/C++ Library/clsString.h"

using namespace std;



class clsCurrency
{

private:

    enum enMode {enEmptyMode=1, enUpdateMode=2};
    enMode _Mode;

    string _Country;
    string _CurrencyCode;
    string _CurrencyName;
    float _Rate;

    static clsCurrency _GetEmptyCurrencyObject()
    {
        return clsCurrency(enMode::enEmptyMode, "", "", "", 0);
    }

    static clsCurrency _ConvertLineToCurrencyObject(string Line)
    {
        vector <string> vCurrencyData = clsString::splitString(Line, "#//#");
        
        return clsCurrency(enMode::enUpdateMode, vCurrencyData[0], vCurrencyData[1], vCurrencyData[2],
                    stof(vCurrencyData[3]));
    }

    static string _ConvertCurrencyObjectToLine(clsCurrency Currency, string Separator = "#//#")
    {
        string Line = "";

        Line += Currency.Country() + Separator;
        Line += Currency.CurrencyCode() + Separator;
        Line += Currency.CurrencyName() + Separator;
        Line += to_string(Currency.Rate());

        return Line;
    }

    static vector <clsCurrency> _LoadCurrencyRecordsToVector()
    {
        vector <clsCurrency> vCurrencies;
        fstream File;

        File.open("Currencies.txt", ios::in);

        if (File.is_open())
        {
            string Line = "";

            while (getline(File, Line))
            {
                clsCurrency Currency = _ConvertLineToCurrencyObject(Line);
                vCurrencies.push_back(Currency);
            }

            File.close();
        }

        return vCurrencies;
    }

    static void _SaveCurrenciesToFile(vector <clsCurrency> Currencies)
    {
        fstream File;

        File.open("Currencies.txt", ios::out);

        if (File.is_open())
        {
            string Line = "";

            for (clsCurrency Currency : Currencies)
            {
                Line = _ConvertCurrencyObjectToLine(Currency);

                File << Line << endl;
            }
            
            File.close();
        }
    }

    void _Update()
    {
        vector <clsCurrency> vCurrencies = _LoadCurrencyRecordsToVector();

        for (clsCurrency& Currency : vCurrencies)
        {
            if (Currency.CurrencyCode() == CurrencyCode())
            {
                Currency = *this;
                break;
            }
        }

        _SaveCurrenciesToFile(vCurrencies);
    }

public:

    clsCurrency(enMode Mode, string Country, string CurrencyCode, string CurrencyName, float Rate)
    {
        _Mode = Mode;
        _Country = Country;
        _CurrencyCode = CurrencyCode;
        _CurrencyName = CurrencyName;
        _Rate = Rate;
    }

    string Country()
    {
        return _Country;
    }

    string CurrencyCode()
    {
        return _CurrencyCode;
    }

    string CurrencyName()
    {
        return _CurrencyName;
    }

    float Rate()
    {
        return _Rate;
    }

    void UpdateRate(float NewRate)
    {
        _Rate = NewRate;
        _Update();
    }

    bool IsEmpty()
    {
        return (_Mode == enMode::enEmptyMode);
    }

    static clsCurrency FindByCode(string Code)
    {
        vector <clsCurrency> vCurrencies = _LoadCurrencyRecordsToVector();

        for (clsCurrency Currency : vCurrencies)
        {
            if (Currency.CurrencyCode() == Code)
            {
                return Currency;
            }
        }

        return _GetEmptyCurrencyObject();
    }

    static clsCurrency FindByCountry(string Country)
    {
        vector <clsCurrency> vCurrencies = _LoadCurrencyRecordsToVector();

        for (clsCurrency Currency : vCurrencies)
        {
            if (Currency.Country() == Country)
            {
                return Currency;
            }
        }

        return _GetEmptyCurrencyObject();
    }

    static bool IsCurrencyExist(string CurrencyCode)
    {
        clsCurrency Currency = clsCurrency::FindByCode(CurrencyCode);
        return !Currency.IsEmpty();
    }

    static vector <clsCurrency> GetCurreciesList()
    {
        return _LoadCurrencyRecordsToVector();
    }



};