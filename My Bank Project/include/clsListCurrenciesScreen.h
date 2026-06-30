#pragma once
#include "clsScreen.h"
#include "clsCurrency.h"

class clsListCurrenciesScreen : protected clsScreen
{

    static void _PrintCurrencyRecordLine(clsCurrency c)
    {

        cout << setw(8) << left << "" << "| " << setw(25) << left << c.getCountry();
        cout << "| " << setw(10) << left << c.getCurrencyCode();
        cout << "| " << setw(30) << left << c.getCurrencyName();
        cout << "| " << setw(15) << left << c.getRate();

    }
public: 


    static void ShowCurrenciesList()
    {
        vector <clsCurrency> vCurrency = clsCurrency::GetCurrencyList();

        string Title = "\t  Currency List Screen";
        string SubTitle = "\t    (" + to_string(vCurrency.size()) + ") currency(s).";

        _DrawScreenHeader(Title, SubTitle);

        cout << setw(8) << left << "" << "\n\t_______________________________________________________";
        cout << "______________________________________________\n" << endl;

        cout << setw(8) << left << "" << "| " << left << setw(25) << "Country";
        cout << "| " << left << setw(10) << "Code";
        cout << "| " << left << setw(30) << "Name";
        cout << "| " << left << setw(15) << "Rate/(1$)";
        cout << setw(8) << left << "" << "\n\t_______________________________________________________";
        cout << "______________________________________________\n" << endl;

        if (vCurrency.size() == 0)
            cout << "\t\t\t\tNo currencies Available In the System!";
        else

            for (clsCurrency c : vCurrency)
            {

                _PrintCurrencyRecordLine(c);
                cout << endl;
            }

        cout << setw(8) << left << "" << "\n\t_______________________________________________________";
        cout << "______________________________________________\n" << endl;
    }
};

