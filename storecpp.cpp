//CS200 Project 3
//Javeria Tariq 22100230
//Zahra Ayaz 22100228

#include<iostream>
#include<string>
#include<fstream>
#include<vector>
#include<ctime>
using namespace std;
int customerid = 0;
int DISPATCHER_ID = 0;
int price = 0;
char DATE[30];
time_t current = time(0);// current date/time based on current system
string current=ctime_s(DATE, sizeof DATE, &current);//convert time to string

template<class T> struct lList {
public:
	T obj;
	lList*next;
};

bool checkPassword(string password) {
	if (password.length() < 8) {
		cout << "Password must have at least 8 characters\n";
		return false;
	}
	int countDigit = 0, countAlpha = 0, countChar = 0;
	for (int i = 0; i < password.length(); i++)
	{
		if (password[i] - 48 >= 0 && password[i] - 48 <= 9) {
			countDigit++;
		}
		else if (password[i] - 65 >= 0 && password[i] - 65 <= 25) {
			countAlpha++;
		}
		else
		{
			countChar++;
		}
	}
	if (countAlpha == 0 || countDigit == 0 || countChar == 0) {
		cout << "Password must be alphanumeric and contain at least one special character and one capital letter" << endl;
		return false;
	}
	return true;
}
template<class p>
class items
{
private:
	string description;
	double price;
	string type;
	lList<p>*head;
public:
	items() {
		description = "";
		price = 0.0;
		type = "";
		head = NULL;
	}
	items(p obj) {
		head = new lList<p>;
		head->obj = obj;
		head->next = NULL;
	}
	string getDescription(){
		return description;
	}
	double getPrice() { return price; }
	string getType() { return type; }
	void setDescription(string d) { description = d; }
	void setPrice(double p) { price = p; }
	void setType(string t) { type = t; }
	void printList() {
		lList<p>*temp = head;
		while (temp != NULL) {
			cout << temp->obj << endl;
			temp = temp->next;
		}
	}
	virtual void print() {
		printList();
	}

	void addTail(p x) {
		if (head == NULL) {
			head = new lList<p>;
			head->obj = x;
			head->next = NULL;
			return;
		}
		lList<p> *temp = head;
		while (temp->next != NULL) {
			temp = temp->next;
		}
		temp->next = new lList<p>;
		temp->next->obj = x;
		temp->next->next = NULL;
	}
	void removeLink(p obj)
	{
		if (head == NULL) { cout << "No items\n"; return; }
		if (head->obj == obj) { lList<p>*temp = head; head = temp->next; delete temp; return; }
		lList<p>*temp = head;
		while (temp->next->obj != obj && temp->next != NULL) { temp = temp->next; }
		lList<p>*temp1 = temp->next;
		temp->next = temp1->next;
		delete temp1;
	}
	virtual void input()
	{
		cin >> description >> price >> type;
	}
	void Remove_Expired_Items(string current_date)
	{
		ifstream fin;
		fin.open("DepartmentData.txt");
		ofstream fout;
		fout.open("Copy.txt", ios::app);
		string line;
		string word;
		if (fin.is_open() == true)
		{
			while (!fin.eof())
			{
				getline(fin, line);


				if (line.substr(2, 5) != "Item:" && line.substr(3, 5) != "Item:") //if that line contains no items than add that text in the copy file
				{
					fout << line << endl;
				}
				else if (line.substr(2, 5) == "Item:" || line.substr(3, 5) == "Item:")
				{
					int Space = 0;
					bool expiry = false;
					for (int i = 0; i < line.length(); i++)
					{
						if (line[i] == ' ')
						{
							Space++;
						}
						if (Space == 4 && (line.substr(8, 7) == "Grocery" || line.substr(9, 7) == "Grocery"))
						{


							string date = line.substr(i + 1, 8); // extract date
							string DAY, MONTH, YEAR;
							DAY = date.substr(0, 2); // extract day
							MONTH = date.substr(3, 2); // extract month
							YEAR = date.substr(6, 2); // extract year

							if (YEAR < current_date.substr(6, 2))//if year of expiry has passed
							{
								expiry = true;
							}
							else if (YEAR == current_date.substr(6, 2)) // If the year is equal, then we check month or day
							{
								if (MONTH < current_date.substr(3, 2))//if expiry month has passed
								{
									expiry = true;
								}
								else if (MONTH == current_date.substr(3, 2)) // if the month is the same then we check day
								{
									if (DAY < current_date.substr(0, 2))//if the expiry day has passed
									{
										expiry = true;
									}
								}
							}
							break;
						}
						else if (Space == 4 && (line.substr(8, 8) == "Medicine" || line.substr(9, 8) == "Medicine"))
						{
							string DATE = line.substr(i + 1, 8);
							string DAY, MONTH, YEAR;
							DAY = DATE.substr(0, 2);
							MONTH = DATE.substr(3, 2);
							YEAR = DATE.substr(6, 2);

							if (YEAR < current_date.substr(6, 2))//if expiry year has passed
							{
								expiry = true;
							}
							else if (YEAR == current_date.substr(6, 2)) // If the year is equal,then we will check month and day
							{
								if (MONTH < current_date.substr(3, 2))//if EXPIRY MONTH HAS PASSED
								{
									expiry = true;
								}
								else if (MONTH == current_date.substr(3, 2)) //  if the month is the same,check day
								{
									if (DAY < current_date.substr(0, 2)) // if the expiry day has passed
									{
										expiry = true;
									}
								}
							}
							break;
						}
						else if (Space == 4) // In  Crockery, no expiry date,

						{
							break;
						}
					}
					if (expiry == false)
					{
						fout << line << endl;
						line.clear();
					}

				}
			}
			fin.close();
			fout.close();
			remove("DepartmentData.txt"); // Removing the previous file
			rename("Copy.txt", "DepartmentData.txt");// Rename the file
		}
	}
	void VIEW_SALE(string index, int &sale) //PRICE OF SOLD ITEMS 
	{
		int SIZE = 0;
		if (index.length() == 1)
		{
			SIZE = 7;
		}
		else
		{
			length = 8;
		}
		index = index + " Item:"; // To compare this string with line in file

		ofstream fout;
		fout.open("Copy.txt", ios::app);
		ifstream fin;					 // Opening the file 
		fin.open("DepartmentData.txt");
		string temp;
		getline(fin, temp);
		if (fin.is_open())
		{
			while (!fin.eof())
			{

				if (temp.substr(0, size) == index)
				{

					int spaces = 0;

					for (int i = 0; i < temp.length(); i++)
					{
						if (ltemp[i] == ' ')
						{
							spaces++;
						}
						if (spaces == 6)
						{
							sale + = stoi(temp.substr(i + 1));
							break;
						}
					}
					getline(fin, temp);
					continue;
				}
				fout << temp << endl;
				temp.clear();
				getline(fin, temp);
			}
			fin.close();
			fout.close();
			remove("DepartmentData.txt");
			rename("Copy.txt", "DepartmentData.txt");
			return;
		}
	};
	friend ostream &operator <<(ostream & out, items& obj)
	{
		lList<p>*temp = obj.head;
		while (temp != NULL) {
			out << temp->obj << endl;
			temp = temp->next;
		}
		return out;
	}
};
class crockery :public items<crockery>
{
	string color;
	string material;
public:
	crockery()
	{
		color = "";
		material = "";
		setType("Grocery");
	}
	void input() {
		items::input();
		cin >> color >> material;
		addTail(*this);
	}
	friend ostream &operator <<(ostream & out, crockery& obj) {
		cout << obj.getDescription() << "\t" << obj.getType() << "\t" << obj.getPrice() << "\t" << obj.color << "\t" << obj.material << endl;
		return out;
	}
	friend istream &operator >>(istream & in, crockery& obj) {
		string d, t;
		double p;
		in >> d >> t >> p >> obj.material >> obj.color;
		obj.setDescription(d);
		obj.setPrice(p);
		return in;
	}
	bool operator !=(crockery&obj) {
		if (getDescription() != obj.getDescription() || getPrice() != obj.getPrice() || getType() != obj.getType() || color != obj.color || material != obj.material)
		{
			return true;
		}
		return false;
	}
	bool operator ==(crockery&obj) {
		if (getDescription() != obj.getDescription() || getPrice() != obj.getPrice() || getType() != obj.getType() || color != obj.color || material != obj.material)
		{
			return false;
		}
		return true;
	}
};
class grocery :public items<grocery> {
	string expiryDate;
	string size;
public:
	grocery() {
		expiryDate = "";
		size = "";
		setType("Grocery");
	}
	void input() {
		items::input();
		cin >> expiryDate >> size;
		addTail(*this);
	}
	friend ostream &operator <<(ostream & out, grocery& obj) {
		cout << obj.getDescription() << "\t" << obj.getType() << "\t" << obj.getPrice() << "\t" << obj.expiryDate << "\t" << obj.size << endl;
		return out;
	}
	friend istream &operator >>(istream & in, grocery& obj) {
		string d, t;
		double p;
		in >> d >> t >> p >> obj.expiryDate >> obj.size;
		obj.setDescription(d);
		obj.setPrice(p);
		return in;
	}
	bool operator !=(grocery&obj) {
		if (getDescription() != obj.getDescription() || getPrice() != obj.getPrice() || getType() != obj.getType() || expiryDate != obj.expiryDate || size != obj.size)
		{
			return true;
		}
		return false;
	}
	bool operator ==(grocery&obj) {
		if (getDescription() != obj.getDescription() || getPrice() != obj.getPrice() || getType() != obj.getType() || expiryDate != obj.expiryDate || size != obj.size)
		{
			return false;
		}
		return true;
	}
};
class medicine :public items<medicine> {
	string expiryDate;
	string potency;
public:
	medicine() {
		expiryDate = "";
		potency = "";
		setType("Medicine");
	}
	void input() {
		items::input();
		cin >> expiryDate >> potency;
		cout << endl;
		addTail(*this);
	}
	friend ostream &operator <<(ostream & out, medicine& obj) {
		out << obj.getDescription() << "\t" << obj.getType() << "\t" << obj.getPrice() << "\t" << obj.expiryDate << " \t" << obj.potency << endl;
		return out;
	}
	friend istream &operator >>(istream & in, medicine& obj) {
		string d, t;
		double p;
		in >> d >> t >> p >> obj.expiryDate >> obj.potency;
		obj.setDescription(d);
		obj.setPrice(p);
		return in;
	}
	bool operator !=(medicine&obj) {
		if (getDescription() != obj.getDescription() || getPrice() != obj.getPrice() || getType() != obj.getType() || expiryDate != obj.expiryDate || potency != obj.potency)
		{
			return true;
		}
		return false;
	}
	bool operator ==(medicine&obj) {
		if (getDescription() != obj.getDescription() || getPrice() != obj.getPrice() || getType() != obj.getType() || expiryDate != obj.expiryDate || potency != obj.potency)
		{
			return false;
		}
		return true;
	}
	void print() {
		items::print();
	}
};
template<class T>
class queue {
	vector<T>Queue;
public:
	void enqueue(T obj) {
		Queue.push_back(obj);
	}
	void dequeue() {
		Queue.erase(Queue.front());
	}
	vector<T> getQ() { return Queue; }
	T peek() { return Queue.front(); }
	int length() { return Queue.size(); }
	friend ostream& operator <<(ostream&out, queue<T> obj)
	{
		for (int i = 0; i < obj.length(); i++) {
			T temp;
			temp = obj.getQ()[i];
			out << temp << endl;
		}
		return out;
	}
};
class orders
{
	int customerID;
	int dispatcherID;
	items<medicine>*m;
	items<crockery>*c;
	items<grocery>*g;
	char orderDate[26];
public:
	orders() {
		customerID = 0;
		dispatcherID = 0;
		time_t current = time(0);// current date/time based on current system
		ctime_s(orderDate, sizeof orderDate, &current);//convert time to string
	}
	template<class q>
	void addItem(q obj)
	{
		if (q == medicine)
		{
			m->addTail(obj);
			return;
		}
		if (q == crockery) {
			c->addTail(obj);
			return;
		}
		if (q == grocery) {
			g->addTail(obj);
			return;
		}
	}
	void setcustomerID(int id) { customerID = id; }
	void setdispatcherID(int id) { dispatcherID = id; }
	void CreateOrder()
	{
		ifstream fin;
		string customer;
		int dispatcherNum = 0;
		string dispatcher;
		fin.open("DepartmentData.txt");

		while (!fin.eof())
		{
			getline(fin, customer);
			if (customer == "")
			{
				break;
			}
			if (customer.substr(2, 8) == "Customer" || customer.substr(3, 8) == "Customer") // If the word "Customer" is found in the extracted line, 

			{
				break;
			}

		}
		fin.close();
		customerid = stoi(customer.substr(0, 1)); // Extract customer's ID
		fin.open("DepartmentData.txt");

		while (!fin.eof())
		{
			getline(fin, dispatcher);
			if (dispatcher == "")
			{
				break;
			}
			if (dispatcher == "")
			{
				break;
			}
			if (dispatcher.substr(2, 10) == "Dispatcher" || dispatcher.substr(3, 10) == "Dispatcher")
			{
				dispatcherNum++;
			}

		}
		fin.close();

		if (dispatcherNum == 0)
		{
			cout << "No dispatcher\n";
			return;
		}
	}

	friend ostream&operator <<(ostream&out, orders&obj) {
		cout << "Order\t" << obj.customerID << "\t" << obj.dispatcherID << endl << obj.c << obj.g << obj.m;
	}
};
class person {
	string name;
public:
	person() { name = ""; }
	void setName(string s) { name = s; }
	string getName() { return name; }
	virtual bool login(string filename) { return 1; }
	virtual void insertItems(items<crockery>*x, items<grocery>*y, items<medicine>*z) { return; };
};
class DISPATCHERS :public person
{
private:
	string VEHICLE;
	string NUMBER;

public:
	DISPATCHERS()
	{
		VEHICLE = " ";
		NUMBER = " ";
	}
	void Add_DISPATCHERS() /// Dispatcher function
	{

		string temp;
		ifstream fin;
		int count = 1;
		fin.open("DepartmentData.txt");
		if (fin.is_open())
		{
			while (!fin.eof()) //for finding the no of dispatchers
			{
				fin >> temp;
				if (temp == "Dispatcher:")
				{
					count++;
				}

			}
		}


		DISPATCHERS * ptr = NULL;
		ptr = new DISPATCHERS; ///Memory ALLOCATION for a new dispatcher

		cout << " PLEASE ENTER the DISPATCHER NAME: \n";
		string s;
		cin >> s;
		ptr->setName(s);
		cout << "ENTER THE VEHICLE NUMBER: \n";
		cin >> ptr->VEHICLE;

		DISPATCHER_ID = count;
		ofstream fout;
		fout.open("DepartmentData.txt", ios::app);
		fout << DISPATCHER_ID << " " << "Dispatcher:" << " " << ptr->getName()<< " " << ptr->VEHICLE << '\n';
	}


};

class customer :public person {
	string password;
	int customerid;
public:
	customer()
	{
		password = "";
		customerid = 0;
	}
	bool signIn(string pass, string user)
	{
		if (pass != password && user != getName()) {
			return false;
		}
		return true;
	}
	int getID(){ return customerid; }
	void setPassword(string p) { password = p; }
	void setID(int i) { customerid = i; }
	bool checkLogin(string user, string inPassowrd)
	{
		int loginCount = 0;
		bool loginCheck = signIn(inPassowrd, user);
		while (loginCount != 2 && loginCheck == false)
		{
			cout << "invalid username or password" << endl;
			cin >> user >> inPassowrd;
			loginCheck = signIn(inPassowrd, user);
			loginCount++;
		}
		return loginCheck;
	}
	bool login(string filename) {
		fstream file(filename, ios::in);
		string first;
		getline(file, first);
		getline(file, first, '\t');
		getline(file, first, '\t');
		cout << first << endl;
		string user, inPassowrd;
		if (first.length() == 0 || first != "Customer") {
			cout << "No customer in system.\nAdd customer first.\n";
			return false;
		}
		cin >> user >> inPassowrd;
		getline(file, first, '\t');
		setName(first);
		getline(file, first, '\t');
		password = first;
		if (checkLogin(user, inPassowrd))
			return true;

	}
	friend istream& operator >>(istream&in, customer& obj) {
		string n;
		in >> obj.customerid >> n >> obj.password;
		obj.setName(n);
		return in;
	}
	friend ostream& operator <<(ostream&out, customer&obj) {
		out << obj.customerid << "\tCustomer\t" << obj.getName() << "\t" << obj.password;
		return out;
	}
};
class admin :public person {
	string password;
public:
	admin() { password = ""; }
	void setPassword(string p) { password = p; }
	string getPassword() { return password; }
	bool signIn(string pass, string user)
	{
		if (pass != password && user != getName()) {
			return false;
		}
		return true;
	}

	void signUp(string filename)
	{
		fstream file(filename, ios::in);
		fstream temp("temp.txt", ios::out);
		string user, pass;
		cin >> user >> pass;
		while (checkPassword(pass) == false) {
			cin >> pass;
		}
		setName(user); password = pass;
		temp << "\t" << "Admin\t" << user << "\t" << pass << endl;
		string line;
		while (getline(file, line)) {
			temp << line << endl;
		}
		temp.close();
		file.close();
		file.open(filename, ios::out);
		temp.open("temp.txt", ios::in);
		while (getline(temp, line)) {
			file << line << endl;
		}
		temp.close();
		temp.open("temp.txt", ios::out);
		temp.close();
		remove("text.txt");
		return;
	}
	bool checkLogin(string user, string inPassowrd)
	{
		int loginCount = 0;
		bool loginCheck = signIn(inPassowrd, user);
		while (loginCount != 2 && loginCheck == false)
		{
			cout << "invalid username or password" << endl;
			cin >> user >> inPassowrd;
			loginCheck = signIn(inPassowrd, user);
			loginCount++;
		}
		return loginCheck;
	}
	bool login(string filename) {
		fstream file(filename, ios::in);
		string first;
		getline(file, first, '\t');
		getline(file, first, '\t');
		cout << first << endl;
		string user, inPassowrd;
		if (first.length() == 0 || first != "Admin") {
			signUp(filename);
			cin >> user >> inPassowrd;
			return checkLogin(user, inPassowrd);
		}
		cin >> user >> inPassowrd;
		getline(file, first, '\t');
		setName(first);
		getline(file, first, '\t');
		password = first;
		return checkLogin(user, inPassowrd);
	}
	void insertItems(items<crockery>*x, items<grocery>*y, items<medicine>*z)
	{
		char c;
		while (true) {
			cout << "Item?(g=grocery,c=crockery,m=medicine)\n";
			cin >> c;
			if (c == 'c')
			{
				x->input();
			}
			if (c == 'g')
			{
				y->input();
			}
			if (c == 'm')
			{
				z->input();
			}
			cout << "Continue?\t(Y/N)\n";
			char choice;
			cin >> choice;
			if (choice == 'N' || choice == 'n') { break; }
		}
	}
	void addCustomers(queue<customer>&c, string filename) {
		int count = c.length() + 1;
		customer temp;
		string n;
		cin >> n;
		string p;
		cin >> p;
		int check = 0;

		while (!checkPassword(p) && check < 2)
		{
			cin >> p;
			check++;
		}
		if (checkPassword(p)) { temp.setName(n); temp.setPassword(p); temp.setID(count); c.enqueue(temp); }
		else { return; }
	}
	friend ostream& operator <<(ostream &out, admin&obj)
	{
		out << "\t" << "Admin\t" << obj.getName() << "\t" << obj.getPassword() << endl;
		return out;
	}
};
class onlineDepartmentalStore
{
	items<grocery>*g;
	items<crockery>*c;
	items<medicine>*m;
	queue<orders>o;
	queue<customer>buyers;
	admin a;
public:
	DISPATCHERS dispatechers;
	onlineDepartmentalStore(string filename)
	{
		g = new grocery;
		c = new crockery;
		m = new medicine;
		ifstream file(filename);
		string line;
		//getline(file, line);
		fstream test;
		while (getline(file, line))
		{
			if (line.substr(2, 8) == "Customer")
			{
				customer dummy;
				string x = line.substr(0, 1);
				x = x + line.substr(10, line.length());
				fstream temp("TempCustomer.txt", ios::out);
				temp << x << endl;
				test.close();
				test.open("TempCustomer.txt", ios::in);
				test >> dummy;
				buyers.enqueue(dummy);
				test.close();
				remove("TempCustomer.txt");
			}
			else
			{
				for (int i = 0; i < line.length(); i++) {
					if (line.substr(i, 7) == "Grocery")
					{
						grocery dummy;
						test.open("PLEASE.txt", ios::out);
						string check = line.substr(6, line.length());
						//cout << check;
						test << check << endl;
						test.close();
						test.open("PLEASE.txt", ios::in);
						test >> dummy;
						//cout << dummy;
						g->addTail(dummy);
						test.close();
						remove("PLEASE.txt");
					}
					if (line.substr(i, 8) == "Medicine")
					{
						medicine dummy;
						fstream test;
						test.open("PLEASE.txt", ios::out);
						string check = line.substr(6, line.length());
						//cout << check;
						test << check << endl;
						test.close();
						test.open("PLEASE.txt", ios::in);
						test >> dummy;
						//cout << dummy;
						m->addTail(dummy);
						test.close();
						remove("PLEASE.txt");
					}
					if (line.substr(i, 8) == "Crockery")
					{
						crockery dummy;
						fstream test;
						test.open("PLEASE.txt", ios::out);
						string check = line.substr(6, line.length());
						//cout << check;
						test << check << endl;
						test.close();
						test.open("PLEASE.txt", ios::in);
						test >> dummy;
						//cout << dummy;
						c->addTail(dummy);
						test.close();
						remove("PLEASE.txt");
					}
				}
			}
		}
	}
	void print() {
		cout << a << endl;
		cout << buyers;
		cout << *g;
		cout << *m << *c;
		return;
	}

	void checkingwhatever(string filename) {

		cout << "admin(A)?customer(C)\n";
		char xyz;
		cin >> xyz;
		if (xyz == 'A' || xyz == 'a') {
			if (a.login(filename)) {
				int option;
				cin >> option;
				if (option == 1)
				{
					a.insertItems(c, g, m);
					fstream file(filename, ios::out);
					file << a << endl;
					file << buyers << endl;
					file << *c;
					file << *g;
					file << *m;
				}
				else if (option == 2)
				{
					a.addCustomers(buyers, filename);
					fstream file(filename, ios::out);
					file << a << endl;
					file << buyers << endl;
					file << *c;
					file << *g;
					file << *m;
				}
				else if (option == 3)
				{
					cout << *c;
					cout << *g;
					cout << *m;
				}
				else if (option == 4)
				{
					g->VIEW_SALE("1", price);
				}
				else if (option == 5)
				{
					g->Remove_Expired_Items(DATE);
				}
				else if (option == 6)
				{
					dispatechers.Add_DISPATCHERS();
				}
				else if (option == 7)
				{
					buyers.dequeue();
				}
				else if (option == 8)
				{
					cout << o;
				}
			}
		}
		else
		{
			customer temp;
			string password;
			cin >> password;
			int i = 0;
			while (i != buyers.length())
			{
				temp = buyers.getQ()[i];
				if (temp.login(password))
				{
					break;
				}
			}
			if (i == buyers.length()) { cout << "No such customer in system\n"; return; }
			cout << *c;
			cout << *g;
			cout << *m;
			orders abc;
			abc.setcustomerID(temp.getID());
			while (1) {
				cout << "Grocery(g)?Crockery(c)?Medicine(m)\n";
				char types;
				cin >> types;
				if (types == 'g') {
					grocery obj;
					cin >> obj;
					abc.addItem(obj);
				}
				if (types == 'c') {
					crockery obj;
					cin >> obj;
					abc.addItem(obj);
				}
				if (types == 'm') {
					medicine obj;
					cin >> obj;
					abc.addItem(obj);
				}
				char cont;
				cout << "continue?(Y/N)\n";
				cin >> cont;
				if (cont == 'N') { break; }
			}
			o.enqueue(abc);
		}
	}
};
int main() {
	onlineDepartmentalStore o1("readitems.txt");
	o1.print();
	o1.checkingwhatever("readitems.txt");
	o1.print();
	system("pause");
}
