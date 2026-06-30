#pragma once
#include "clsScreen.h"
#include "clsInputValidate.h"
#include "clsCurrency.h"





class clsFindCurrencyScreen : protected clsScreen
{

	enum enOption{enByCode = 1, enByCountry = 2};

	static string ReadFromUser(string whatToRead)
	{
		string input;
		cout << "Please enter " << whatToRead << ": ";
		cin >> input;
		return input;
	}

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

public:

	static void ShowFindCurrencyScreen()
	{
		_DrawScreenHeader("\t  Find Currency Screen");

		cout << "Find by [1] code or [2] country: ";
		enOption option = (enOption) clsInputValidate::ReadShortNumberBetween(1, 2);
		clsCurrency currency = clsCurrency::FindByCode("");
		switch (option)
		{
		case enOption::enByCode:
		{
			currency = clsCurrency::FindByCode(ReadFromUser("Code"));
			break;
		}
		case enOption::enByCountry:
		{
			currency = clsCurrency::FindByCountry(ReadFromUser("Country"));
			break;
		}
		}

		if (!currency.IsEmpty())
		{
			_PrintCurrency(currency);
		}
		else
		{
			cout << "Not Found";
		}


	}
};

