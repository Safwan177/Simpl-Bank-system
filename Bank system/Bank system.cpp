#include <iostream>
#include<vector>
#include<string>
#include<iomanip>
#include<fstream>

using namespace std;
const string FileName = "bank.txt";

struct stCielntData
{
	string AcountNum = "";
	string PinCode = "";
	string Name = "";
	string Phone = "";
	double AccountBalance = 0;
	bool MarkToDelet = false;
}; 

void GoBackToMainMenu();
enum enclint
{
	eShowclint = 1,eAddclint=2,eDeleteclint=3,
	eUpdatclint=4,eFindclint=5,eExsit=6
};
string ReadString()
{
	string name ;
	cout << "inter account number ";
	cin >> name;
	//getline(cin, name);
	return name;

}

void Formating(short x)
{
	cout << "-----------------------------------------\n";
	switch (x)
	{
	case 1:
	{
		cout << setw(30) << "Show client screen\n";
		break;
	}
	case 2:
	{
		cout << setw(30) << "Add new client screen\n";
		break; 
	}
	case 3:
		
	{
		cout << setw(30) << "Delete client screen\n";
		break;
	}
	case 4:
	{
		cout << setw(30) << "Update client screen\n";
		break;
	}
	case 5:
		
	{
		cout << setw(30) << "Find client screen\n";
		break;
	}

	}
	cout << "-----------------------------------------\n\n";
}
vector<string> SplitString(string S1, string   Delim)
{
	vector<string> vString;
	short pos = 0;
	string sWord;
	// define a string variable
	// use find() function to get the position of the delimiters  
	while ((pos = S1.find(Delim)) != std::string::npos) {
		sWord = S1.substr(0, pos);
		//store the word   if (sWord !="")  
		{
			vString.push_back(sWord);
		}
		S1.erase(0, pos + Delim.length());
		/* erase() until positon and move to next word. */
	}
	if (S1 != "")
	{
		vString.push_back(S1);
		// it adds last word of the string.
	}
	return vString;
}
stCielntData ConvertLineToRecord(string s, string delim = "#//#")
{
	vector<string>vs;
	vs = SplitString(s, delim);
	stCielntData clint;

	clint.AcountNum = vs[0];
	clint.PinCode = vs[1];
	clint.Name = vs[2];
	clint.Phone = vs[3];
	clint.AccountBalance = stod(vs[4]);
	return clint;
}


vector <stCielntData> LoadCleintsDataFromFile(string FileName)
{
	vector< stCielntData> vClint;

	fstream bank;
	bank.open(FileName, ios::in);

	if (bank.is_open())
	{
		string lin;
		stCielntData stClint;
		while (getline(bank, lin))
		{
			stClint = ConvertLineToRecord(lin);
			vClint.push_back(stClint);
		}
	}
	bank.close();
	return vClint;

}

 
bool Sertch(stCielntData& stClint, string AcountNum)
{
	vector< stCielntData> vClint = LoadCleintsDataFromFile(FileName);

	for (stCielntData x : vClint)
	{
		if (x.AcountNum == AcountNum)
		{
			stClint = x;
			return 1;
		}
	}
	return 0;
}

void PrintClientRecord(stCielntData clint)
{
	cout << "\n\nThe following is the extracted client record:\n";
	cout << "\nAccout Number: " << clint.AcountNum;
	cout << "\nPin Code     : " << clint.PinCode;
	cout << "\nName         : " << clint.Name;
	cout << "\nPhone        : " << clint.Phone;
	cout << "\nAccount Balance: " << clint.AccountBalance;
}

void SertcUsingAccountNum(string acountnumber)
{
	stCielntData stClint;

	if (Sertch(stClint, acountnumber))
	{
		PrintClientRecord(stClint);

	}
	else

	{
		cout << "the account number is " << acountnumber << "not foumd";
	}
}
//********1*********




void PrintClientRecordWhithFormating(stCielntData clint)
{
	cout << "| " << left << setw(15) << clint.AcountNum;
	cout << "| " << left << setw(10) << clint.PinCode;
	cout << "| " << left << setw(40) << clint.Name;
	cout << "| " << left << setw(12) << clint.Phone;
	cout << "| " << left << setw(12) << clint.AccountBalance;
}
void PrintAllClintData()
{
	
	system("cls"); 
	Formating(1);
	vector< stCielntData> vClint = LoadCleintsDataFromFile(FileName);
	cout << "\t\t\t\t\t list(" << vClint.size() << ")clints" << endl;
	cout << "\n_______________________________________________________";
	cout << "_________________________________________\n" << endl;
	cout << "| " << left << setw(15) << "Accout Number";
	cout << "| " << left << setw(10) << "Pin Code";
	cout << "| " << left << setw(40) << "Client Name";
	cout << "| " << left << setw(12) << "Phone";
	cout << "| " << left << setw(12) << "Balance";
	cout << "\n_______________________________________________________";
	cout << "_________________________________________\n" << endl;
	for (stCielntData& stclint : vClint)
	{
		PrintClientRecordWhithFormating(stclint);
		cout << endl;
	}
	cout << "\n_______________________________________________________";
	cout << "_________________________________________\n" << endl;
	cout << "prees any key to go back to main menue " << system("pos");
}

//***********2************

bool Sertch( string AcountNum)
{
	vector< stCielntData> vClint = LoadCleintsDataFromFile(FileName);

	for (stCielntData x : vClint)
	{
		if (x.AcountNum == AcountNum)
		{
			return 1;
		}
	}
	return 0;
}
stCielntData ReadCielntData(stCielntData& CielntData)
{
	cout << "enter account number : ";
	getline(cin >> ws, CielntData.AcountNum);
	while (Sertch(CielntData.AcountNum))
	{
		cout << "enter anether account number plase : ";
		getline(cin , CielntData.AcountNum);
	}

	cout << "\nenter pincode : ";
	getline(cin, CielntData.PinCode);
	cout << "\nenter name : ";
	getline(cin, CielntData.Name);
	cout << "\nenter phone : ";
	getline(cin, CielntData.Phone);
	cout << "\nenter AccountBalance : ";
	cin >> CielntData.AccountBalance;
	return CielntData;

}
stCielntData ReadCielntDataToUpDate(stCielntData& CielntData)
{
	cout << "\nenter pincode : ";
	getline(cin >> ws, CielntData.PinCode);
	cout << "\nenter name : ";
	getline(cin, CielntData.Name);
	cout << "\nenter phone : ";
	getline(cin, CielntData.Phone);
	cout << "\nenter AccountBalance : ";
	cin >> CielntData.AccountBalance;
	return CielntData;

}

string ConvertDataToLine(stCielntData& CielntData, string seperator = "#//#")
{
	string s = "";
	s = CielntData.AcountNum + seperator;
	s += CielntData.PinCode + seperator;
	s += CielntData.Name + seperator;
	s += CielntData.Phone + seperator;
	s += to_string(CielntData.AccountBalance);
	return s;
}
 
void ConvertStringToFile(string data, string FileName2)
{
	fstream bank2;
	bank2.open(FileName2, ios::out | ios::app);
	if (bank2.is_open())
	{
		bank2 << data << endl;
	}

	bank2.close();
}

void AddNewClint()
{
	stCielntData clintData;

	ReadCielntData(clintData);
	ConvertStringToFile(ConvertDataToLine(clintData), FileName);
}


void AddNEWClinteS()
{
	
	char x = 0;
	do
	{
		system("cls");
		Formating(2);
		AddNewClint();
		cout << "\n clint added secsusful,do you want to add mor cilint ?(Y/N)";
		cin >> x;
	} while (x == 'y' || x == 'Y');
}
//**************3********

bool Sertch(vector< stCielntData> vClint, stCielntData& stClint, string AcountNum)
{


	for (stCielntData x : vClint)
	{
		if (x.AcountNum == AcountNum)
		{
			stClint = x;
			return true;
		}
	}
	return false;
}


void DeletMarkClint(vector<stCielntData>& vs)
{
	fstream bank;
	string clint = "";
	bank.open(FileName, ios::out);
	if (bank.is_open())
	{
		for (stCielntData x : vs)
		{
			if (x.MarkToDelet == false)
			{
				clint = ConvertDataToLine(x);

				bank << clint << "\n";

			}
		}
		bank.close();
	}
}

void MarkForDelete(vector<stCielntData>& vs, string AcountNumber)
{

	for (stCielntData x : vs)
	{
		if (x.AcountNum == AcountNumber)
		{
			x.MarkToDelet = true;
		}
	}
}

void DeleteClientByAccountNumber()
{
	system("cls");
	Formating(3);
	string AcountNumber = ReadString();

	vector<stCielntData> vs = LoadCleintsDataFromFile(FileName);

	stCielntData stClint;

	if (Sertch(vs, stClint, AcountNumber))
	{
		PrintClientRecord(stClint);
		char x = 'n';
		cout << "\nare you sure do you want to delet clint";

		cin >> x;

		if (x == 'y' || x == 'Y')
		{
			MarkForDelete(vs, AcountNumber);
			DeletMarkClint(vs);
		}
	}
	else

	{
		cout << "the account number is " << AcountNumber << "not foumd";
	}
}
//*******************4************
void LoadVectorToFile(vector<stCielntData>& vs)
{
	fstream bank;
	string clint = "";
	bank.open(FileName, ios::out);
	if (bank.is_open())
	{
		for (stCielntData x : vs)
		{
				clint = ConvertDataToLine(x);

				bank << clint << "\n";

		}
		bank.close();
	}
}
void UpDateClint()
{
	system("slc");
	vector<stCielntData> vs = LoadCleintsDataFromFile(FileName);

	Formating(4);
	string AcontNumber = ReadString();
	stCielntData stClint;
	if (Sertch(vs, stClint, AcontNumber))
	{
		for (stCielntData& x : vs)
		{
			if (x.AcountNum == AcontNumber)
			{
				PrintClientRecord(x);
				ReadCielntDataToUpDate(x);
			//	LoadVectorToFile(vs);
				cout << "the clint is update";
			}
			
		}
	}
	else
		cout << "the account numper is not found ";
}

//***********5////////////
void FindClient()
{
	system("cls");
	vector<stCielntData> vs = LoadCleintsDataFromFile(FileName);

	Formating(5);
	stCielntData client;
	string AcountNumber = ReadString();
	if (Sertch(vs, client, AcountNumber))
	{
		PrintClientRecord(client);
		}
}

void bank(enclint clint)
{
	system("cls");
	//vector < stCielntData> vs = LoadCleintsDataFromFile(FileName);

	switch (clint)
	{
	case enclint::eShowclint:
	{
		PrintAllClintData();
		GoBackToMainMenu();
		break;
	}
	case enclint::eAddclint:
	{
		AddNEWClinteS();
		GoBackToMainMenu();
		break;
	}
	case enclint::eDeleteclint:
	{	
		DeleteClientByAccountNumber();
		GoBackToMainMenu();
	    break;
	}
	case enclint::eUpdatclint:
	{
		UpDateClint();
		GoBackToMainMenu();
		break;
	}
	case enclint::eFindclint:
	{
		FindClient();
		GoBackToMainMenu();
		break;

	}
	}
}

void ShowOption()
{
	cout << "--------------------------------------------------------------\n";
	cout << setw(40) << "Main Menue Screen\n";
	cout << "--------------------------------------------------------------\n";
	cout << "[1] Show Clients List\n";
	cout << "[2] Add new Client \n";
	cout << "[3] Delete clint\n";
	cout << "[4] Update client\n";
	cout << "[5] Find client\n";
	cout << "[6] Exit\n";
	short x = 0;
	cout << "choose what do you want to do ? [from1 to 6]";
	cin >> x;
	bank(enclint(x));

}
void GoBackToMainMenu()
{
	cout << "enter any key to go back to main screen";
	system("pause>0");
	ShowOption();
}
int main()
{
	ShowOption();
	
}
