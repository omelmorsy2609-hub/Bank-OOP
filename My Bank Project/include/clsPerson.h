#pragma once
#include <iostream>
using namespace std;

class clsPerson
{
	string _firstName, _lastName, _email, _phone;
public:

	clsPerson( string firstName, string lastName, string email, string phone)
	{
		setFirstName(firstName);
		setLastName(lastName);
		setEmail(email);
		setPhone(phone);
	}

	void setFirstName(string firstName)
	{
		_firstName = firstName;
	}

	string getFirstName()
	{
		return _firstName;
	}

	_declspec(property(get = getFirstName, put = setFirstName))string FirstName;

	void setLastName(string lastName)
	{
		_lastName = lastName;
	}

	string getLastName()
	{
		return _lastName;
	}

	_declspec(property(get = getLastName, put = setLastName))string LastName;

	string getFullName()
	{
		return _firstName + " " + _lastName;
	}

	void setEmail(string email)
	{
		_email = email;
	}

	string getEmail()
	{
		return _email;
	}

	_declspec(property(get = getEmail, put = setEmail))string Email;

	void setPhone(string phone)
	{
		_phone = phone;
	}

	string getPhone()
	{
		return _phone;
	}

	_declspec(property(get = getPhone, put = setPhone))string Phone;

};

