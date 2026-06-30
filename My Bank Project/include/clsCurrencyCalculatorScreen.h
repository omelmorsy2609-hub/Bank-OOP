#pragma once
#include "clsScreen.h"
#include "clsCurrency.h"

class clsCurrencyCalculatorScreen : protected clsScreen
{
	static string _ReadCode(string whatToRead)
	{
		string s;
		cout << "\nEnter " << whatToRead << " code: ";
		cin >> s;
		return s;
	}

	static float _ReadAmount()
	{
		float amount;
		cout << "\nEnter amount to exchange: ";
		cin >> amount;
		return amount;
	}

	static void _PrintCurrency(clsCurrency c)
	{
		cout << "\n______________________________________________";
		cout << "\nCountry          : " << c.getCountry();
		cout << "\nCurrency Code    : " << c.getCurrencyCode();
		cout << "\nCurrency Name    : " << c.getCurrencyName();
		cout << "\nRate             : " << c.getRate();
		cout << "\n_______________________________________________\n\n";

	}

	static clsCurrency _ReadCurrency(string name)
	{
		string code = _ReadCode(name);

		while (!clsCurrency::IsCurrencyExist(code))
		{
			cout << "Not found, enter another code: ";
			cin >> code;
		}

		return clsCurrency::FindByCode(code);
	}

public:

	static void ShowCurrencyCalculatrScreen()
	{
		string again = "y";

		while (again == "y" || again == "Y") {

			system("cls");

			_DrawScreenHeader("\tCurrency Calculator Screen");

			clsCurrency currency1 = _ReadCurrency("currency1");

			clsCurrency currency2 = _ReadCurrency("currency2");

			float amount = _ReadAmount();

			cout << "\nConverting from: \n";

			_PrintCurrency(currency1);

			float amountInDollar = clsCurrency::ConvertCurrency(currency1, clsCurrency::FindByCode("USD"), amount);

			cout << amount << " " << currency1.getCurrencyCode() << " = " << amountInDollar << " USD\n\n";

			if (currency2.getCurrencyCode() != "USD")
			{
				cout << "Converting from USD to: \n";

				_PrintCurrency(currency2);

				float amountInC2 = clsCurrency::ConvertCurrency(clsCurrency::FindByCode("USD"), currency2, amountInDollar);

				cout << amount << " " << currency1.getCurrencyCode() << " = " << amountInC2 << " " << currency2.getCurrencyCode();

			}

			cout << "\n\nDo you want to perform another calculation? y/n? ";
			cin >> again;
		}

		
	}
};

