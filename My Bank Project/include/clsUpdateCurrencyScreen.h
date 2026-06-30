#pragma once
#include "clsScreen.h"
#include "clsInputValidate.h"
#include "clsCurrency.h"


class clsUpdateCurrencyScreen : protected clsScreen
{
	static void _PrintCurrency(clsCurrency c)
	{
		cout << "\nCurrency Card:";
		cout << "\n______________________________________________";
		cout << "\nCountry          : " << c.getCountry();
		cout << "\nCurrency Code    : " << c.getCurrencyCode();
		cout << "\nCurrency Name    : " << c.getCurrencyName();
		cout << "\nRate             : " << c.getRate();
		cout << "\n_______________________________________________";

	}
	
	static bool _AreYouSure(string message)
	{
		string s;
		cout << message;
		cin >> s;
		return (s == "y" || s == "Y");
	}

	static void _UpdateHeader()
	{
		cout << "\n\nUpdate Currency Rate\n";
		cout << "_________________________\n\n";
	}

public:

	static void ShowFindCurrencyScreen()
	{
		_DrawScreenHeader("\t Update Currency Screen");
		string code;
		cout << "Enter Currency Code: ";
		cin >> code;

		clsCurrency currency = clsCurrency::FindByCode(code);

		if (!currency.IsEmpty())
		{
			_PrintCurrency(currency);

			if (_AreYouSure("\n\nAre you sure you want to update the rate of this currency? y/n? "))
			{
				_UpdateHeader();
				cout << "Enter new rate: ";
				double rate = clsInputValidate::ReadDblNumber();
				currency.UpdateRate(rate);
				cout << "\n\nCurrency rate updated successfully\n";
				_PrintCurrency(currency);
			}

		}
		
	}

};

