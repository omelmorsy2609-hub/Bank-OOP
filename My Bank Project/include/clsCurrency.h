#pragma once
#include <iostream>
#include <string>
#include <vector>
#include <fstream>
#include "clsString.h"

using namespace std;
class clsCurrency
{
	enum enMode{eEmptyMode = 1, eUpdateMode = 2};

	enMode _Mode;
	string _Country, _CurrencyCode, _CurrencyName;
	float _Rate;

	static clsCurrency _ConvertLineToCurrency(string line)
	{
		vector<string> vInfo = clsString::Split(line, "#//#");
		return clsCurrency(enMode::eUpdateMode, vInfo[0], vInfo[1], vInfo[2], stof(vInfo[3]));
	}

	string _CovertCurrencyToLine(clsCurrency c, string sep = "#//#")
	{
		string record = c.getCountry() + sep + c.getCurrencyCode() + sep + c.getCurrencyName() + sep;
		record += to_string(c.getRate());
		return record;
	}

	static vector<clsCurrency> _LoadCurrencies()
	{
		vector<clsCurrency> vCurrency;
		fstream file;
		file.open("currencies.txt", ios::in);
		if (file.is_open())
		{
			string line;
			while (getline(file, line))
			{
				vCurrency.push_back(_ConvertLineToCurrency(line));
			}

			file.close();
		}
		return vCurrency;
	}

	void _SaveCurrenciesToFile(vector<clsCurrency> vCurrency)
	{
		fstream file;
		file.open("currencies.txt", ios::out);
		if (file.is_open())
		{
			for (clsCurrency &c : vCurrency)
			{
				file << _CovertCurrencyToLine(c) << endl;
			}
			file.close();
		}
	}

	void _Update()
	{
		vector<clsCurrency> vCurrency = _LoadCurrencies();
		for (clsCurrency &currency : vCurrency)
		{
			if (currency.getCurrencyCode() == _CurrencyCode)
			{
				currency = *this;
				break;
			}
		}
		_SaveCurrenciesToFile(vCurrency);

	}

	static clsCurrency _GetEmptyCurrency()
	{
		return clsCurrency(enMode::eEmptyMode, "", "", "", 0);
	}

public:

	clsCurrency(enMode mode, string country, string currencyCode, string currencyName, float rate)
	{
		_Mode = mode;
		_Country = country;
		_CurrencyCode = currencyCode;
		_CurrencyName = currencyName;
		_Rate = rate;
	}

	bool IsEmpty()
	{
		return _Mode == enMode::eEmptyMode;
	}

	string getCountry()
	{
		return _Country;
	}

	string getCurrencyCode()
	{
		return _CurrencyCode;
	}

	string getCurrencyName()
	{
		return _CurrencyName;
	}

	void UpdateRate(float rate)
	{
		_Rate = rate;
		_Update();
	}

	float getRate()
	{
		return _Rate;
	}

	static clsCurrency FindByCode(string code)
	{
		code = clsString::UpperAllString(code);
		vector<clsCurrency> vC = _LoadCurrencies();
		for (clsCurrency& c : vC)
		{
			if (c.getCurrencyCode() == code)
			{
				return c;
			}
		}
		return _GetEmptyCurrency();
	}

	static clsCurrency FindByCountry(string country)
	{
		country = clsString::UpperAllString(country);
		vector<clsCurrency> vC = _LoadCurrencies();
		for (clsCurrency& c : vC)
		{
			if (clsString::UpperAllString(c.getCountry()) == country)
			{
				return c;
			}
		}
		return _GetEmptyCurrency();
	}

	static bool IsCurrencyExist(string code)
	{
		clsCurrency c = FindByCode(code);
		return (!c.IsEmpty());
	}

	static vector<clsCurrency> GetCurrencyList()
	{
		return _LoadCurrencies();
	}

	static float ConvertCurrency(clsCurrency sourceC, clsCurrency destC, float amount)
	{
		return (amount / sourceC.getRate()) * destC.getRate();
	}

};

