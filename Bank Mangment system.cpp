#include <iostream>
#include<string>
#include<windows.h>
#include<vector>
#include<fstream>
#include<iomanip>
#include <cctype>
#include <ctime>
using namespace std;
const string cleintfile("clein.txt");

void ShowMainMenue();
void Show_transaction_menue();

enum entrasactiont {
	Deposit = 1, ewithdraw = 2, totalblank = 3, showmainmenue = 4
};

enum enmainmenueoption {
	List_Cleints = 1, Add_Cleint = 2,
	Delete_Cleint = 3, Update_Cleint = 4,
	Find_Cleint = 5, Deposaction = 6, Exit = 7
};

struct stcleints {
	string acontnumber;
	string pincod;
	string name;
	string phon;
	string blank;
	string time;
	bool markcleint = false;

};

//داله تقوم بعرض الوقت
string getCurrentDateTime() {
	time_t now = time(0);
	tm* ltm = localtime(&now);
	char buffer[11];
	strftime(buffer, sizeof(buffer), "%Y-%m-%d", ltm);
	return string(buffer);
}

// دالة لتغيير لون النص
//void SetColor(int color) {
//    SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), color);
//}

vector<string>SepliterString(string v, string g) {
	short pos = 0;
	string sword;
	vector<string>vstring;

	while ((pos = v.find(g)) != std::string::npos) {
		sword = v.substr(0, pos);
		if (sword != "") {
			vstring.push_back(sword);
		}
		v.erase(0, pos + g.length());
	}
	if (v != "") {
		vstring.push_back(v);
	}
	return vstring;
}


stcleints converttoline(string line, string dal = "//") {

	vector<string>vstring = SepliterString(line, dal);
	stcleints cleint;
	cleint.acontnumber = vstring[0];
	cleint.pincod = vstring[1];
	cleint.name = vstring[2];
	cleint.phon = vstring[3];
	cleint.blank = vstring[4];
	cleint.time = vstring[5];

	return cleint;
}

string Convert_Record(stcleints cleint, string line = "//") {

	string dal = "";
	dal += cleint.acontnumber + line;
	dal += cleint.pincod + line;
	dal += cleint.name + line;
	dal += cleint.phon + line;
	dal += cleint.blank + line;
	dal += cleint.time;
	return dal;
}
vector<stcleints>loadcleintdata(string filename) {

	fstream myfile;
	vector<stcleints>vcleint;
	string line;
	stcleints cleint;

	myfile.open(filename, ios::in);
	if (myfile.is_open()) {

		while (getline(myfile, line)) {
			cleint = converttoline(line);
			vcleint.push_back(cleint);
		}
		myfile.close();
	}
	return vcleint;
}


void printcleintcard(stcleints cleint) {
	cout << "|" << left << setw(7) << cleint.acontnumber;
	cout << "|" << left << setw(7) << cleint.pincod;
	cout << "|" << left << setw(17) << cleint.name;
	cout << "|" << left << setw(11) << cleint.phon;
	cout << "|" << left << setw(9) << cleint.blank;
	cout << "|" << left << setw(5) << cleint.time;
}

void Showlistcleint() {
	vector<stcleints>vcleint = loadcleintdata(cleintfile);

	cout << "__________________________________________________________________\n";
	cout << "\t\t\t the cleints (" << vcleint.size() << ") \n";
	cout << "__________________________________________________________________\n";
	cout << "|" << left << setw(6) << "accont ";
	cout << "|" << left << setw(6) << "bin cod ";
	cout << "|" << left << setw(16) << "name ";
	cout << "|" << left << setw(11) << "phon ";
	cout << "|" << left << setw(9) << "Balance";
	cout << "|" << left << setw(5) << "time";
	cout << "\n__________________________________________________________________\n";
	if (vcleint.size() == 0) {
		cout << " no cleint in the system ";
	}
	else {
		for (stcleints& cleint : vcleint) {
			printcleintcard(cleint);
			cout << endl;
		}
	}
	cout << "___________________________________________________________________\n";
}


void printcleint(stcleints cleint)
{
	cout << "\nThe following are the client details: ✅\n";
	cout << "\----------------------\n";
	cout << "Account Number:" << cleint.acontnumber;
	cout << "\nPin Code       : " << cleint.pincod;
	cout << "\nName             : " << cleint.name;
	cout << "\nPhone            : " << cleint.phon;
	cout << "\nAccount Balance: " << cleint.blank;
	cout << "\ntime       : " << cleint.time << endl;
	cout << "\-------------------------\n";
}



bool chakname(string& name) {
	for (char v : name) {
		if (!isalpha(v) && v != ' ') {
			return false;
		}
	}
	return true;
}
bool chakpincod(string& pin) {
	for (char c : pin) {
		if (!isdigit(c)) {
			return false;
		}
	}
	return true;
}
bool chakphon(string& phon) {
	if (phon.length() != 9) {
		return false;
	}
	if (phon.substr(0, 1) != "7") {
		return false;
	}
	for (char c : phon) {
		if (!isdigit(c)) {
			return false;
		}
	}
	return true;
}

bool clientexist_by_acc(string accont, string fileName)
{
	fstream myFile;
	myFile.open(fileName, ios::in);
	if (myFile.is_open())
	{
		stcleints cleint;
		string line;
		while (getline(myFile, line))
		{
			cleint = converttoline(line);
			if (cleint.acontnumber == accont)
			{
				myFile.close();
				return true;
			}
		}
		myFile.close();
	}
	return false;
}

stcleints Read_Cleint() {
	stcleints cleint;
	cout << " enter the accont number :";
	getline(cin >> ws, cleint.acontnumber);

	while (clientexist_by_acc(cleint.acontnumber, cleintfile)) {
		cout << "the accont number is reserved [" << cleint.acontnumber << "]❌ ..\n";
		cout << " enter the accont number :";
		getline(cin >> ws, cleint.acontnumber);
	}

	do {
		cout << " enter the pin cod  :";
		getline(cin, cleint.pincod);
		if (!chakpincod(cleint.pincod)) {
			cout << "the pin cod which you entered incorect❌ \n";
		}
	} while (!chakpincod(cleint.pincod));

	do {
		cout << " enter the name :";
		getline(cin, cleint.name);
		if (!chakname(cleint.name)) {
			cout << "the name which you entered incorect❌ \n";
		}
	} while (!chakname(cleint.name));


	do {
		cout << " enter the phon number :";
		getline(cin, cleint.phon);
		if (!chakphon(cleint.phon)) {
			cout << "the phon which you entered incorect❌ \n";
		}
	} while (!chakphon(cleint.phon));


	do {
		cout << " enter the accont blank :";
		cin >> cleint.blank;
		if (!chakpincod(cleint.blank)) {
			cout << "the blank which you entered incorect❌ \n";
		}
	} while (!chakpincod(cleint.blank));

	cleint.time = getCurrentDateTime();

	return cleint;
}



void Add_to_file(string filename, string data) {
	stcleints cleint;
	fstream myfile;
	myfile.open(filename, ios::out | ios::app);
	if (myfile.is_open()) {
		myfile << data << endl;
		myfile.close();
	}
}

void Adde_Cleint() {
	stcleints cleint = Read_Cleint();
	Add_to_file(cleintfile, Convert_Record(cleint));
}
void Add_New_Cleints() {
	char cho = 'y';
	do {
		Adde_Cleint();
		cout << " Do you want to add another cleint [Y/N]";
		cin >> cho;
	} while (cho == 'y' || cho == 'Y');
}






bool findcleint(string acountnumber, vector<stcleints>vcleint, stcleints& cleint)
{
	for (stcleints C : vcleint)
	{
		if (C.acontnumber == acountnumber)
		{
			cleint = C;
			return true;
		}
	}
	return false;
}


bool markcleint(string acontnumber, vector<stcleints>& vcleint) {
	for (stcleints& c : vcleint) {
		if (c.acontnumber == acontnumber) {
			c.markcleint = true;
			return true;
		}
	}
	return false;
}


vector<stcleints>sevecleint(string filename, vector<stcleints>vcleint) {
	fstream myfile;
	myfile.open(filename, ios::out);
	string data;
	if (myfile.is_open()) {
		for (stcleints c : vcleint) {
			if (c.markcleint == false) {
				data = Convert_Record(c);
				myfile << data << endl;
			}
		}
		myfile.close();
	}
	return vcleint;
}

bool deletcleint(string acontnumber, vector<stcleints>& vcleint) {
	stcleints cleint;
	char en = 'no';
	if (findcleint(acontnumber, vcleint, cleint)) {
		printcleint(cleint);
		cout << "wat do you delet cleint [y/ N]";
		cin >> en;
		if (en == 'y' || en == 'Y') {
			markcleint(acontnumber, vcleint);
			sevecleint(cleintfile, vcleint);
			vcleint = loadcleintdata(cleintfile);
			cout << "cleint delet succsr ✅";
			return true;
		}
	}
	else
	{
		cout << "the cleint is (" << acontnumber << ")not fond ❌ " << endl;
	}
	return false;

}


string readaconut() {
	string acont;
	cout << "enter the acont number :";
	cin >> acont;
	return acont;
}

stcleints chandcleint(string acontnumber) {
	stcleints cleint;
	cleint.acontnumber = acontnumber;
	cout << "enter the pin cod ";
	getline(cin >> ws, cleint.pincod);
	cout << "enter the name ";
	getline(cin, cleint.name);
	cout << "enter the phon ";
	getline(cin, cleint.phon);
	cout << "enter the blank ";
	getline(cin, cleint.blank);

	return cleint;
}

bool Updetcleint(string acontnumber, vector<stcleints>& vcleint) {
	stcleints cleint;
	char en = 'no';
	if (findcleint(acontnumber, vcleint, cleint)) {
		printcleint(cleint);
		cout << "wat do you delet cleint [y/ N]";
		cin >> en;
		if (en == 'y' || en == 'Y') {
			for (stcleints& c : vcleint) {
				if (c.acontnumber == acontnumber) {
					c = chandcleint(acontnumber);
					break;
				}
			}
			sevecleint(cleintfile, vcleint);
			cout << "cleint Updet succsr ✅\n";
			return true;
		}
	}
	else
	{
		cout << "the cleint is (" << acontnumber << ")not fond ❌ " << endl;
	}
	return false;

}



void Show_Updet_Cleint() {
	cout << "'≠≠≠≠≠≠≠≠≠≠≠≠≠≠≠≠≠≠≠≠≠≠≠≠≠≠≠≠≠≠≠≠≠≠\n";
	cout << "\tUpdet Cleints Screen \n";	cout << "'≠≠≠≠≠≠≠≠≠≠≠≠≠≠≠≠≠≠≠≠≠≠≠≠≠≠≠≠≠≠≠≠≠≠\n";
	vector<stcleints>vcleint = loadcleintdata(cleintfile);
	string acontnumber = readaconut();
	Updetcleint(acontnumber, vcleint);

}
void Show_Delet_Cleint() {
	cout << "'≠≠≠≠≠≠≠≠≠≠≠≠≠≠≠≠≠≠≠≠≠≠≠≠≠≠≠≠≠≠≠≠≠≠\n";
	cout << "\tdelete Cleints Screen \n";	cout << "'≠≠≠≠≠≠≠≠≠≠≠≠≠≠≠≠≠≠≠≠≠≠≠≠≠≠≠≠≠≠≠≠≠≠\n";
	vector<stcleints>vcleint = loadcleintdata(cleintfile);
	string acontnumber = readaconut();
	deletcleint(acontnumber, vcleint);

}
void Show_Add_Cleint() {
	cout << "'\n≠≠≠≠≠≠≠≠≠≠≠≠≠≠≠≠≠≠≠≠≠≠≠≠≠≠≠≠≠≠≠≠≠≠\n";
	cout << "\tAdd New Cleints Screen \n";	cout << "'≠≠≠≠≠≠≠≠≠≠≠≠≠≠≠≠≠≠≠≠≠≠≠≠≠≠≠≠≠≠≠≠≠≠\n";
	Add_New_Cleints();
}

void Show_Find_Cleint() {
	cout << "'\n≠≠≠≠≠≠≠≠≠≠≠≠≠≠≠≠≠≠≠≠≠≠≠≠≠≠≠≠≠≠≠≠≠≠\n";
	cout << "\tfind Cleints Screen \n";	cout << "'≠≠≠≠≠≠≠≠≠≠≠≠≠≠≠≠≠≠≠≠≠≠≠≠≠≠≠≠≠≠≠≠≠≠\n";
	stcleints cleint;	vector<stcleints>vcleint = loadcleintdata(cleintfile);
	string acontnumber = readaconut();

	if (findcleint(acontnumber, vcleint, cleint)) {
		printcleint(cleint);
	}
	else {
		cout << "\n--------------------------------\n";
		cout << "the cleint [" << acontnumber << "] not fond\n";
		cout << "--------------------------------\n";
	}

}

void Show_End_Cleint() {
	cout << "'\n≠≠≠≠≠≠≠≠≠≠≠≠≠≠≠≠≠≠≠≠≠≠≠≠≠≠≠≠≠≠≠≠≠\n";
	cout << "\tfinish the program :)\n";	cout << "'≠≠≠≠≠≠≠≠≠≠≠≠≠≠≠≠≠≠≠≠≠≠≠≠≠≠≠≠≠≠≠≠\n";

}

bool transaction(string acontnumber, double amont, vector<stcleints>& vcleint) {
	char ch;
	cout << "the emont the  cleint [Y/N]";
	cin >> ch;
	if (ch == 'y' || ch == 'Y') {
		for (stcleints& v : vcleint) {
			if (v.acontnumber == acontnumber) {
				double blenk = stod(v.blank);
				blenk += amont;
				if (blenk < 0) {
					cout << "insufficient blank <0 :";
					return false;
				}
				v.blank = to_string(blenk);
				v.time = getCurrentDateTime();

				sevecleint(cleintfile, vcleint);
				cout << "cleint mony is succsr ✅[" << v.blank << "].\n";
				return true;
			}
		}
	}
	return false;
}

void show_deposaction() {
	stcleints cleint;
	vector<stcleints>vcleint = loadcleintdata(cleintfile);
	string acontnumber = readaconut();
	while (!findcleint(acontnumber, vcleint, cleint)) {
		cout << "the acont number [" << acontnumber << "] not fond..?\n ";
		acontnumber = readaconut();
	}
	double amont;
	printcleint(cleint);
	cout << "enter the amont mony :";
	cin >> amont;
	transaction(acontnumber, amont, vcleint);
}

void show_withdraw() {
	stcleints cleint;
	vector<stcleints>vcleint = loadcleintdata(cleintfile);
	string acontnumber = readaconut();
	while (!findcleint(acontnumber, vcleint, cleint)) {
		cout << "the acont number [" << acontnumber << "] not fond..?\n ";
		acontnumber = readaconut();
	}
	double amont;
	printcleint(cleint);
	cout << "enter the amont mony :";
	cin >> amont;
	transaction(acontnumber, amont * -1, vcleint);
}


void GoBackTomaintransaction() {
	cout << "prees any key to go back to main transaction ..\n";
	system("pause>0");
	Show_transaction_menue();

}

void GoBackToMainMenu() {
	cout << "prees any key to go back to main menue ..\n";
	system("pause>0");
	ShowMainMenue();
}
short Readoption() {
	short choice;
	cout << "Choose What Do You Want To Do [1/6]..?";
	cin >> choice;
	return choice;
}

void performtransaction(entrasactiont trasaction) {
	switch (trasaction) {
	case entrasactiont::Deposit:
		system("cls");
		show_deposaction();
		GoBackTomaintransaction();
		break;
	case entrasactiont::ewithdraw:
		system("cls");
		show_withdraw();
		GoBackTomaintransaction();
		break;
	case entrasactiont::totalblank:
		system("cls");
		Showlistcleint();
		GoBackTomaintransaction();
		break;
	case entrasactiont::showmainmenue:
		system("cls");
		ShowMainMenue();
		break;

	}
}


void Show_transaction_menue() {
	system("cls");	cout << "≈≈≈≈≈≈≈≈≈≈≈≈≈≈≈≈≈≈≈≈≈≈≈≈≈≈≈≈≈≈≈≈≈≈≈\n";
	cout << "\ttransaction menue screen\n";	cout << "≈≈≈≈≈≈≈≈≈≈≈≈≈≈≈≈≈≈≈≈≈≈≈≈≈≈≈≈≈≈≈≈≈≈≈\n";
	cout << "   [1] Deposit• \n";
	cout << "   [2] withdraw• \n";
	cout << "   [3] total cleint• \n";
	cout << "   [4] main menue• \n";
	cout << "≈≈≈≈≈≈≈≈≈≈≈≈≈≈≈≈≈≈≈≈≈≈≈≈≈≈≈≈≈≈≈≈≈≈≈\n";
	performtransaction((entrasactiont)Readoption());
}

void PreFromMainMenuOption(enmainmenueoption  mainmenuoption) {
	switch (mainmenuoption) {
	case enmainmenueoption::List_Cleints:
		system("cls");
		Showlistcleint();
		GoBackToMainMenu();
		break;
	case enmainmenueoption::Add_Cleint:
		system("cls");
		Show_Add_Cleint();
		GoBackToMainMenu();
		break;
	case enmainmenueoption::Delete_Cleint:
		system("cls");
		Show_Delet_Cleint();
		GoBackToMainMenu();
		break;
	case enmainmenueoption::Update_Cleint:
		system("cls");
		Show_Updet_Cleint();
		GoBackToMainMenu();
		break;
	case enmainmenueoption::Find_Cleint:
		system("cls");
		Show_Find_Cleint();
		GoBackToMainMenu();
		break;
	case enmainmenueoption::Deposaction:
		system("cls");
		Show_transaction_menue();

		break;
	case enmainmenueoption::Exit:
		system("cls");
		Show_End_Cleint();

		break;
	}
}

void ShowMainMenue() {
	system("cls");	cout << "≈≈≈≈≈≈≈≈≈≈≈≈≈≈≈≈≈≈≈≈≈≈≈≈≈≈≈≈≈≈≈≈≈≈≈\n";
	cout << "\tMain Menue Screen \n";	cout << "≈≈≈≈≈≈≈≈≈≈≈≈≈≈≈≈≈≈≈≈≈≈≈≈≈≈≈≈≈≈≈≈≈≈≈\n";
	cout << "   [1] List Cleints• \n";
	cout << "   [2] Add Cleint• \n";
	cout << "   [3] Delete Cleint• \n";
	cout << "   [4] EUpdet Cleint• \n";
	cout << "   [5] Find Cleint• \n";
	cout << "   [6] Trenaction• \n";
	cout << "   [7] Exit• \n";
	cout << "≈≈≈≈≈≈≈≈≈≈≈≈≈≈≈≈≈≈≈≈≈≈≈≈≈≈≈≈≈≈≈≈≈≈≈\n";
	PreFromMainMenuOption((enmainmenueoption)Readoption());
}



int main() {

	ShowMainMenue();

	system("pause>0");

	return 0;
}