#pragma once
#include "clsScreen.h"





class clsTransferLogScreen : protected clsScreen
{
	static void _printTransferLogRecord(clsBankClient::stTransferLog log)
	{
		cout << setw(8) << left << "" << "| " << setw(20) << left << log.dateTime;
		cout << "| " << setw(12) << left << log.accNo1;
		cout << "| " << setw(12) << left << log.accNo2;
		cout << "| " << setw(12) << left << log.amount;
		cout << "| " << setw(12) << left << log.balance1;
		cout << "| " << setw(12) << left << log.balance2;
		cout << "| " << setw(12) << left << log.userName;

	}



public :

	static void ShowTransferLogScreen()
	{

		vector<clsBankClient::stTransferLog> vLogs = clsBankClient::getTransferLogVector();
		string Title = "\tTransfer Log Screen";
		string SubTitle = "\t    (" + to_string(vLogs.size()) + ") register(s).";

		_DrawScreenHeader(Title, SubTitle);


		cout << setw(8) << left << "" << "\n\t_______________________________________________________";
		cout << "_________________________________________\n" << endl;

		cout << setw(8) << left << "" << "| " << left << setw(20) << "Date/Time";
		cout << "| " << left << setw(12) << "s.acc";
		cout << "| " << left << setw(12) << "d.acc";
		cout << "| " << left << setw(12) << "amount";
		cout << "| " << left << setw(12) << "s.balance";
		cout << "| " << left << setw(12) << "d.balance";
		cout << "| " << left << setw(12) << "username";
		cout << setw(8) << left << "" << "\n\t_______________________________________________________";
		cout << "_________________________________________\n" << endl;



		if (vLogs.size() == 0)
			cout << "\t\t\t\tNo transfers!";
		else

			for (clsBankClient::stTransferLog log : vLogs)
			{
				_printTransferLogRecord(log);
				cout << endl;
			}

		cout << setw(8) << left << "" << "\n\t_______________________________________________________";
		cout << "_________________________________________\n" << endl;
	}
};

