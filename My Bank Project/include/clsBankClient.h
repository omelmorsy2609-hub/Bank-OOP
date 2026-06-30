#pragma once
#include "clsPerson.h"
#include <vector>
#include "clsString.h"
#include <iomanip>
#include <string>
#include <fstream>
using namespace std;
class clsBankClient :public clsPerson
{
	enum enMode{eEmptyMode, eUpdateMode, eAddNewMode};
	enMode _mode;
	string _accountNo, _pinCode;
	float _accountBalance;
	bool _markedForDelete = false;

	struct stTransferLog;

	static clsBankClient _convertLineToClientObject(string line)
	{
		vector<string> vClientInfo = clsString::Split(line, "#//#");
		return clsBankClient(vClientInfo[0], vClientInfo[1], vClientInfo[2], vClientInfo[3],
			eUpdateMode,vClientInfo[4], vClientInfo[5], stof(vClientInfo[6]));
	}

	static string _ConverClientObjectToLine(clsBankClient Client, string Seperator = "#//#")
	{

		string stClientRecord = "";
		stClientRecord += Client.FirstName + Seperator;
		stClientRecord += Client.LastName + Seperator;
		stClientRecord += Client.Email + Seperator;
		stClientRecord += Client.Phone + Seperator;
		stClientRecord += Client.getAccountNumber() + Seperator;
		stClientRecord += Client.PinCode + Seperator;
		stClientRecord += to_string(Client.AccountBalance);

		return stClientRecord;

	}

	static clsBankClient _getEmptyClientObject()
	{
		return clsBankClient("", "", "", "", eEmptyMode, "", "", 0);
	}

	static  vector <clsBankClient> _LoadClientsDataFromFile()
	{

		vector <clsBankClient> vClients;

		fstream MyFile;
		MyFile.open("Clients.txt", ios::in);//read Mode

		if (MyFile.is_open())
		{

			string Line;


			while (getline(MyFile, Line))
			{

				clsBankClient Client = _convertLineToClientObject(Line);

				vClients.push_back(Client);
			}

			MyFile.close();

		}

		return vClients;

	}

	static void _SaveCleintsDataToFile(vector <clsBankClient> vClients)
	{

		fstream MyFile;
		MyFile.open("Clients.txt", ios::out);//overwrite

		string DataLine;

		if (MyFile.is_open())
		{

			for (clsBankClient C : vClients)
			{
				if (!C._markedForDelete) {
					DataLine = _ConverClientObjectToLine(C);
					MyFile << DataLine << endl;
				}
			}

			MyFile.close();

		}

	}

	void _Update()
	{
		vector <clsBankClient> _vClients;
		_vClients = _LoadClientsDataFromFile();

		for (clsBankClient& C : _vClients)
		{
			if (C.getAccountNumber() == getAccountNumber())
			{
				C = *this;
				break;
			}

		}

		_SaveCleintsDataToFile(_vClients);

	}

	void _AddDataLineToFile(string  stDataLine)
	{
		fstream MyFile;
		MyFile.open("Clients.txt", ios::out | ios::app);

		if (MyFile.is_open())
		{

			MyFile << stDataLine << endl;

			MyFile.close();
		}

	}

	void _addNew()
	{
		_AddDataLineToFile(_ConverClientObjectToLine(*this));
	}

	string _PrepareTransferLogRecord(float Amount, clsBankClient DestinationClient,
		string UserName, string Seperator = "#//#")
	{
		string TransferLogRecord = "";
		TransferLogRecord += clsDate::GetSystemDateTimeString() + Seperator;
		TransferLogRecord += getAccountNumber() + Seperator;
		TransferLogRecord += DestinationClient.getAccountNumber() + Seperator;
		TransferLogRecord += to_string(Amount) + Seperator;
		TransferLogRecord += to_string(AccountBalance) + Seperator;
		TransferLogRecord += to_string(DestinationClient.AccountBalance) + Seperator;
		TransferLogRecord += UserName;
		return TransferLogRecord;
	}

	void _RegisterTransferLog(float Amount, clsBankClient DestinationClient, string UserName)
	{

		string stDataLine = _PrepareTransferLogRecord(Amount, DestinationClient, UserName);

		fstream MyFile;
		MyFile.open("TransferLog.txt", ios::out | ios::app);

		if (MyFile.is_open())
		{

			MyFile << stDataLine << endl;

			MyFile.close();
		}

	}

	static stTransferLog _ConvertLineToTransferLogStruct(string line)
	{
		vector<string> vInfo = clsString::Split(line, "#//#");
		stTransferLog stLog;
		stLog.dateTime = vInfo[0];
		stLog.accNo1 = vInfo[1];
		stLog.accNo2 = vInfo[2];
		stLog.amount = stod(vInfo[3]);
		stLog.balance1 = stod(vInfo[4]);
		stLog.balance2 = stod(vInfo[5]);
		stLog.userName = vInfo[6];
		return stLog;
	}

public:

	struct stTransferLog
	{
		string dateTime, accNo1, accNo2, userName;
		double amount, balance1, balance2;
	};

	clsBankClient(string firstName, string lastName, string email, string phone,
		enMode mode, string accountNo, string pinCode, float balance)
		: clsPerson(firstName, lastName, email, phone)
	{
		_mode = mode;
		_accountNo = accountNo;
		_pinCode = pinCode;
		_accountBalance = balance;
	}

	bool isEmpty()
	{
		return (_mode == enMode::eEmptyMode);
	}

	enMode getMode()
	{
		return _mode;
	}

	string getAccountNumber()
	{
		return _accountNo;
	}

	void setPinCode(string code)
	{
		_pinCode = code;
	}

	string getPinCode()
	{
		return _pinCode;
	}

	_declspec(property(get = getPinCode, put = setPinCode))string PinCode;

	void setAccountBalance(float balance)
	{
		_accountBalance = balance;
	}

	float getAccountBalance()
	{
		return _accountBalance;
	}

	_declspec(property(get = getAccountBalance, put = setAccountBalance))float AccountBalance;

	static clsBankClient find(string accountNo)
	{
		fstream file;
		file.open("clients.txt", ios::in);
		if (file.is_open())
		{
			string line;
			while (getline(file, line))
			{
				clsBankClient client = _convertLineToClientObject(line);
				if (client.getAccountNumber() == accountNo)
				{
					file.close();
					return client;
				}
			}

			file.close();

			return _getEmptyClientObject();
		}
		
	}

	static clsBankClient find(string accountNo, string pinCode)
	{
		fstream file;
		file.open("clients.txt", ios::in);
		if (file.is_open())
		{
			string line;
			while (getline(file, line))
			{
				clsBankClient client = _convertLineToClientObject(line);
				if (client.getAccountNumber() == accountNo && client.PinCode==pinCode)
				{
					file.close();
					return client;
				}
			}

			file.close();

			return _getEmptyClientObject();
		}

	}

	static bool doesClientExist(string accountNo)
	{
		clsBankClient client = find(accountNo);
		return !client.isEmpty();
	}

	enum enSaveResults { svFaildEmptyObject = 0, svSucceeded = 1, svFaildAccountNumberExists = 2};

	enSaveResults Save()
	{

		switch (_mode)
		{
		case enMode::eEmptyMode:
		{

			return enSaveResults::svFaildEmptyObject;
		}

		case enMode::eUpdateMode:
		{
			_Update();

			return enSaveResults::svSucceeded;
		}
		case enMode::eAddNewMode:
		{
			_addNew();
			_mode = enMode::eUpdateMode;
			return enSaveResults::svSucceeded;
		}


		}



	}

	static clsBankClient GetAddNewClientObject(string AccountNumber)
	{
		return clsBankClient("", "", "", "", enMode::eAddNewMode, AccountNumber, "", 0);
	}

	bool Delete()
	{
		vector <clsBankClient> _vClients;
		_vClients = _LoadClientsDataFromFile();

		for (clsBankClient& C : _vClients)
		{
			if (C.getAccountNumber() == _accountNo)
			{
				C._markedForDelete = true;
				break;
			}

		}

		_SaveCleintsDataToFile(_vClients);

		*this = _getEmptyClientObject();

		return true;

	}

	static vector <clsBankClient> GetClientsList()
	{
		return _LoadClientsDataFromFile();
	}

	static float GetTotalBalances()
	{
		vector <clsBankClient> vClients = clsBankClient::GetClientsList();

		double TotalBalances = 0;

		for (clsBankClient Client : vClients)
		{

			TotalBalances += Client.AccountBalance;
		}

		return TotalBalances;

	}

	void Deposit(double Amount)
	{
		_accountBalance += Amount;
		Save();
	}

	bool Withdraw(double Amount)
	{
		if (Amount > _accountBalance)
		{
			return false;
		}
		else
		{
			_accountBalance -= Amount;
			Save();
			return true;
		}

	}

	bool Transfer(double amount, clsBankClient &destClient, string userName)
	{
		if (amount > AccountBalance)
		{
			return false;
		}

		Withdraw(amount);
		destClient.Deposit(amount);
		_RegisterTransferLog(amount, destClient, userName);
		return true;
	}

	static vector<stTransferLog> getTransferLogVector()
	{
		vector<stTransferLog> vLogs;
		fstream file;
		file.open("TransferLog.txt", ios::in);
		if (file.is_open())
		{
			string line;
			while (getline(file, line))
			{
				vLogs.push_back(_ConvertLineToTransferLogStruct(line));
			}

			file.close();
		}

		return vLogs;
	}

};

