#pragma once
#include "clsScreen.h"

class clsRegisterLoginScreen : protected clsScreen
{
	static void _printLoginRegisterRecord(clsUser::stLoginRegister log)
	{
		cout << setw(8) << left << "" << "| " << setw(25) << left << log.dateTime;
		cout << "| " << setw(20) << left << log.username;
		cout << "| " << setw(12) << left << log.password;
		cout << "| " << setw(20) << left << log.permissions;
	}

public:

	static void showRegisterLoginList()
	{
		if (!CheckAccessRights(clsUser::enPermissions::pLoginRegisters))
			return;

		vector<clsUser::stLoginRegister> vRegisters = clsUser::getLoginRegisterVector();
		string Title = "\tLogin Register List Screen";
		string SubTitle = "\t    (" + to_string(vRegisters.size()) + ") register(s).";

		_DrawScreenHeader(Title, SubTitle);


		cout << setw(8) << left << "" << "\n\t_______________________________________________________";
		cout << "_________________________________________\n" << endl;

		cout << setw(8) << left << "" << "| " << left << setw(25) << "Date/Time";
		cout << "| " << left << setw(20) << "UserName";
		cout << "| " << left << setw(12) << "Password";
		cout << "| " << left << setw(20) << "Permissions";
		cout << setw(8) << left << "" << "\n\t_______________________________________________________";
		cout << "_________________________________________\n" << endl;
		
		

		if (vRegisters.size() == 0)
			cout << "\t\t\t\tNo one used the system!";
		else

			for (clsUser::stLoginRegister log : vRegisters)
			{
				_printLoginRegisterRecord(log);
				cout << endl;
			}

		cout << setw(8) << left << "" << "\n\t_______________________________________________________";
		cout << "_________________________________________\n" << endl;

	}
};

