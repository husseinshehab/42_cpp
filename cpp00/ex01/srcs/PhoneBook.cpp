#include <iostream>
#include <iomanip>
#include <cstdlib>
#include "PhoneBook.hpp"

using std::cout;
using std::cin;
using std::endl;
using std::string;

PhoneBook::PhoneBook() : count(0){};


void display_contact_info(Contact contact)
{
	cout << endl;
	cout << "First name: " << contact.getFirstName() << endl;
	cout << "Last name: " << contact.getLastName() << endl;
	cout << "Nickname: " << contact.getNickname() << endl;
	cout << "Phone number: " << contact.getPhoneNumber() << endl;
	cout << "Darkest secret: " << contact.getDarkestSecret() << endl;
	cout << endl;
}

string getFormattedField(const string& field)
{
	if (field.length() > 10)
		return field.substr(0,9) + ".";
	return field;
}

bool correct_number(const string input)
{
    if(!input.empty() && input.find_first_not_of("0123456789") != std::string::npos)
        return true;
    return false;
}

void PhoneBook::addContact(void)
{
    Contact new_contact;
    string input;

    cout << "First Name: ";
    getline(cin, input);
    new_contact.setFirstName(input);

    cout << "Last Name: ";
    getline(cin, input);
    new_contact.setLastName(input);

    cout << "Nickname: ";
    getline(cin, input);
    new_contact.setNickName(input);

    do {
        cout << "Enter Phone number (only numbers): ";
        getline(cin, input);
    } while(correct_number(input));
    new_contact.setPhoneNumber(input);

    cout << "Darkest secret (we promise not to tell anyone): ";
    getline(cin, input);
    new_contact.setDarkestSecret(input);

    contacts[count % MAX_CONTACTS] = new_contact;
    count++;
    cout << "Contact added successfully" << endl;
}

void PhoneBook::searchContact(void)
{
    if(count == 0)
    {
        cout << "There are no contacts to display!!" << endl;
        return;
    }

    cout << "\n|     Index|First Name| Last Name|  Nickname|" << endl;
    for(int i = 0; i < count; i++)
    {
        cout << "|" << std::right << std::setw(10) << i << "|";
        cout << std::right << std::setw(10) << getFormattedField(contacts[i].getFirstName()) << "|";
        cout << std::right << std::setw(10) << getFormattedField(contacts[i].getLastName()) << "|";
        cout << std::right << std::setw(10) << getFormattedField(contacts[i].getNickname()) << "|";
        cout << endl;
    }

    string index;
    int int_index;

    do
    {
        cout << "Enter the index of the contact you want to display: ";
        getline(cin, index);
        int_index = atoi(index.c_str());
    } while(correct_number(index) || int_index < 0 || int_index >= count);

    display_contact_info(contacts[int_index]);
}
