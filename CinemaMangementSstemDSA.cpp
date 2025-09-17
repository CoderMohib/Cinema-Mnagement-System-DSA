#include <iostream>
#include <cstring>
#include <Windows.h>
#include <conio.h>
#include <fstream>
using namespace std;

//%%%%%%%%%%%%%%%%%%%%%  WELCOME PAGE %%%%%%%%%%%%%%%%%%%%%%%%
void WELCOMEPAGE()
{
    cout << endl
         << endl;
    cout << "****************************************\n";
    cout << "      Welcome to Universal Cinema\t\n";
    cout << "****************************************\n";
    cout << "----------------------------------------\n";
    cout << "   Press Any key to go to main menu \n";
    cout << "----------------------------------------\n";
    getche();
    system("cls");
}
//%%%%%%%%%%%%%%%%%%%%%  WELCOME PAGE END %%%%%%%%%%%%%%%%%%%%%
void input()
{
    cout << "****************************************\n";
    cout << "%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%\n";
    cout << "\t1. CARTOON SHOW \n";
    cout << "\t2. HOLLYWOOD SHOWS \n";
    cout << "\t3. BOLLYWOOD SHOWS \n";
    cout << "\t0. RETURN \n";
    cout << "****************************************\n";
    cout << "%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%\n";
}
//%%%%%%%%%%%%%%%%%%%%%  MAIN CODE %%%%%%%%%%%%%%%%%%%%%%%%
struct EmployeeNode
{
    string employeeName;
    string employeeID;
    string employeeAge;
    string employeePost;
    EmployeeNode *next;
    EmployeeNode *prev;
    EmployeeNode()
    {
        next = NULL;
        prev = NULL;
    }
};
struct ShowsNode
{
    string showName;
    string showPrice;
    string showSeats;
    string showID;
    ShowsNode *next;
    ShowsNode *prev;
    ShowsNode()
    {
        next = NULL;
        prev = NULL;
    }
};
class EmployeeLinkedList
{
private:
    EmployeeNode *headNode;
    EmployeeNode *currentNode;
    int size;

public:
    EmployeeLinkedList() : size(0)
    {
        headNode = currentNode = NULL;
        ImportData();
    }
    bool isEmpty()
    {
        return headNode == NULL;
    }
    void ImportData()
    {
        ifstream Employee;
        Employee.open("Employee.txt", ios::app); // opening in append mode just for personal satisfaction
        while (Employee.eof() == 0)
        {
            string Temp[4] = {""}; // initializing array with empty string at every index

            string EmployeeTouple = "";
            getline(Employee, EmployeeTouple);
            if (EmployeeTouple == "") // if it is empty row you will skip to next row
            {
                continue;
            }
            int cols = 0;
            string EmployeeField = "";
            for (int j = 0; j < EmployeeTouple.length(); j++) // breaking row that we input into different values
            {
                if (EmployeeTouple[j] != ',') // if , does not occur keep adding character in temp_row
                {
                    EmployeeField += EmployeeTouple[j];
                }
                else
                {
                    Temp[cols] = EmployeeField;
                    cols++;
                    EmployeeField = "";

                    if (cols == 4)
                    {
                        addEmployee(Temp[0], Temp[1], Temp[2], Temp[3]);
                    }
                }
            }
        }
        Employee.close();
    }
    void ExportData()
    {
        ofstream Employee;
        Employee.open("Employee.txt", ios::trunc); // opening file in truncate mode so that original content in replaced
        // exporting employee data
        if (!isEmpty())
        {
            currentNode = headNode;
            while (currentNode != NULL)
            {
                Employee << currentNode->employeeName << ","
                         << currentNode->employeeID << ","
                         << currentNode->employeeAge << ","
                         << currentNode->employeePost << "," << endl;
                currentNode = currentNode->next;
            }
        }
        Employee.close();
    }
    void addEmployee(string name, string ID, string age, string post)
    {
        EmployeeNode *newNode = new EmployeeNode();
        newNode->employeeName = name;
        newNode->employeeID = ID;
        newNode->employeePost = post;
        newNode->employeeAge = age;
        newNode->next = NULL;
        newNode->prev = NULL;
        if (!isEmpty())
        {
            currentNode = headNode;
            while (currentNode->next != NULL)
            {
                currentNode = currentNode->next;
            }
            currentNode->next = newNode;
            newNode->prev = currentNode;
        }
        else
        {
            headNode = newNode;
        }
        currentNode = newNode;
        size++;
    }
    void deleteEmployee(string ID)
    {
        if (isEmpty())
        {
            cout << "List Empty!" << endl;
            return;
        }
        currentNode = headNode;
        while (currentNode != NULL && currentNode->employeeID != ID)
        {
            currentNode = currentNode->next;
        }
        if (currentNode == NULL)
        {
            cout << "No such Employee Found!" << endl;
            return;
        }
        if (currentNode == headNode)
        {
            headNode = currentNode->next;
            if (headNode != NULL)
            {
                headNode->prev = NULL;
            }
        }
        else if (currentNode->next == NULL)
        {
            currentNode->prev->next = NULL;
        }
        else
        {
            currentNode->prev->next = currentNode->next;
            currentNode->next->prev = currentNode->prev;
        }
        delete currentNode;
        currentNode = NULL;
        cout << "Employee Deleted SuccessFully!" << endl;
        size--;
    }
    void displayAllEmployees()
    {
        if (isEmpty())
        {
            cout << "List Empty!" << endl;
            return;
        }
        currentNode = headNode;
        while (currentNode != NULL)
        {
            cout << currentNode->employeeName << "  "
                 << currentNode->employeeID << "  "
                 << currentNode->employeeAge << "  "
                 << currentNode->employeePost << "  \n";
            currentNode = currentNode->next;
        }
        cout << endl;
    }
    void displaySpecificEmployee(string ID)
    {
        if (isEmpty())
        {
            cout << "List Empty!" << endl;
            return;
        }
        currentNode = headNode;
        while (currentNode != NULL && currentNode->employeeID != ID)
        {
            currentNode = currentNode->next;
        }
        if (currentNode == NULL)
        {
            cout << "No such Employee Found!" << endl;
            return;
        }
        cout << currentNode->employeeName << "  "
             << currentNode->employeeID << "  "
             << currentNode->employeeAge << "  "
             << currentNode->employeePost << "  \n";
    }
};
class CartoonShows
{
private:
    ShowsNode *headNode;
    ShowsNode *currentNode;
    int size;

public:
    CartoonShows() : size(0), headNode(NULL), currentNode(NULL) { ImportData(); }

    bool isEmpty()
    {
        return headNode == NULL;
    }
    void ExportData()
    {
        ofstream Cartoon;
        Cartoon.open("Cartoon.txt", ios::trunc); // opening file in truncate mode so that original content in replaced
        // exporting Cartoon data
        if (!isEmpty())
        {
            currentNode = headNode;
            while (currentNode != NULL)
            {
                Cartoon << currentNode->showName << ","
                        << currentNode->showID << ","
                        << currentNode->showPrice << ","
                        << currentNode->showSeats << "," << endl;
                currentNode = currentNode->next;
            }
        }
        Cartoon.close();
    }
    void ImportData()

    {
        ifstream Cartoon;
        Cartoon.open("Cartoon.txt", ios::app); // opening in append mode just for personal satisfaction
        while (Cartoon.eof() == 0)
        {
            string Temp[4] = {""}; // initializing array with empty string at every index

            string CartoonTouple = "";
            getline(Cartoon, CartoonTouple);
            if (CartoonTouple == "") // if it is empty row you will skip to next row
            {
                continue;
            }
            int cols = 0;
            string CartoonField = "";
            for (int j = 0; j < CartoonTouple.length(); j++) // breaking row that we input into different values
            {
                if (CartoonTouple[j] != ',') // if , does not occur keep adding character in temp_row
                {
                    CartoonField += CartoonTouple[j];
                }
                else
                {
                    Temp[cols] = CartoonField;
                    cols++;
                    CartoonField = "";

                    if (cols == 4)
                    {
                        addShow(Temp[0], Temp[2], Temp[3], Temp[1]);
                    }
                }
            }
        }
        Cartoon.close();
    }
    void addShow(string name, string price, string seats, string ID)
    {
        ShowsNode *newNode = new ShowsNode();
        newNode->showName = name;
        newNode->showPrice = price;
        newNode->showSeats = seats;
        newNode->showID = ID;
        newNode->next = NULL;
        newNode->prev = NULL;

        if (!isEmpty())
        {
            currentNode = headNode;
            while (currentNode->next != NULL)
            {
                currentNode = currentNode->next;
            }
            currentNode->next = newNode;
            newNode->prev = currentNode;
        }
        else
        {
            headNode = newNode;
        }
        currentNode = newNode;
        size++;
    }

    void deleteShow(string ID)
    {
        if (isEmpty())
        {
            cout << "List Empty!" << endl;
            return;
        }
        currentNode = headNode;
        while (currentNode != NULL && currentNode->showID != ID)
        {
            currentNode = currentNode->next;
        }
        if (currentNode == NULL)
        {
            cout << "No such Show Found!" << endl;
            return;
        }
        if (currentNode == headNode)
        {
            headNode = currentNode->next;
            if (headNode != NULL)
            {
                headNode->prev = NULL;
            }
        }
        else if (currentNode->next == NULL)
        {
            currentNode->prev->next = NULL;
        }
        else
        {
            currentNode->prev->next = currentNode->next;
            currentNode->next->prev = currentNode->prev;
        }
        delete currentNode;
        currentNode = NULL;
        cout << "Show Deleted Successfully!" << endl;
        size--;
    }

    void displayAllShows()
    {
        if (isEmpty())
        {
            cout << "List Empty!" << endl;
            return;
        }
        currentNode = headNode;
        while (currentNode != NULL)
        {
            cout << currentNode->showName << "  "
                 << currentNode->showID << "  "
                 << currentNode->showPrice << "  "
                 << currentNode->showSeats << "  \n";
            currentNode = currentNode->next;
        }
        cout << endl;
    }

    string getSpecificShow(string ID, char ch)
    {
        if (isEmpty())
        {
            cout << "List Empty!" << endl;
            return "s";
        }
        currentNode = headNode;
        while (currentNode != NULL && currentNode->showID != ID)
        {
            currentNode = currentNode->next;
        }
        if (currentNode == NULL)
        {
            cout << "No such Show Found!" << endl;
            return "s";
        }
        if (ch == 'p')
            return currentNode->showPrice;
        else
            return currentNode->showSeats;
    }
    void updateShow(string id, int tickets)
    {
        currentNode = headNode;
        while (currentNode != NULL && currentNode->showID != id)
        {
            currentNode = currentNode->next;
        }
        currentNode->showSeats = to_string(tickets);
        ExportData();
    }
};
class BollywoodShows
{
private:
    ShowsNode *headNode;
    ShowsNode *currentNode;
    int size;

public:
    BollywoodShows() : size(0), headNode(NULL), currentNode(NULL) { ImportData(); }

    bool isEmpty()
    {
        return headNode == NULL;
    }
    void ExportData()
    {
        ofstream Bollywood;
        Bollywood.open("Bollywood.txt", ios::trunc); // opening file in truncate mode so that original content in replaced
        // exporting Bollywood data
        if (!isEmpty())
        {
            currentNode = headNode;
            while (currentNode != NULL)
            {
                Bollywood << currentNode->showName << ","
                          << currentNode->showID << ","
                          << currentNode->showPrice << ","
                          << currentNode->showSeats << "," << endl;
                currentNode = currentNode->next;
            }
        }
        Bollywood.close();
    }
    void ImportData()
    {
        ifstream Bollywood;
        Bollywood.open("Bollywood.txt", ios::app); // opening in append mode just for personal satisfaction
        while (Bollywood.eof() == 0)
        {
            string Temp[4] = {""}; // initializing array with empty string at every index

            string BollywoodTouple = "";
            getline(Bollywood, BollywoodTouple);
            if (BollywoodTouple == "") // if it is empty row you will skip to next row
            {
                continue;
            }
            int cols = 0;
            string BollywoodField = "";
            for (int j = 0; j < BollywoodTouple.length(); j++) // breaking row that we input into different values
            {
                if (BollywoodTouple[j] != ',') // if , does not occur keep adding character in temp_row
                {
                    BollywoodField += BollywoodTouple[j];
                }
                else
                {
                    Temp[cols] = BollywoodField;
                    cols++;
                    BollywoodField = "";

                    if (cols == 4)
                    {
                        addShow(Temp[0], Temp[2], Temp[3], Temp[1]);
                    }
                }
            }
        }
        Bollywood.close();
    }
    void addShow(string name, string price, string seats, string ID)
    {
        ShowsNode *newNode = new ShowsNode();
        newNode->showName = name;
        newNode->showPrice = price;
        newNode->showSeats = seats;
        newNode->showID = ID;
        newNode->next = NULL;
        newNode->prev = NULL;

        if (!isEmpty())
        {
            currentNode = headNode;
            while (currentNode->next != NULL)
            {
                currentNode = currentNode->next;
            }
            currentNode->next = newNode;
            newNode->prev = currentNode;
        }
        else
        {
            headNode = newNode;
        }
        currentNode = newNode;
        size++;
    }

    void deleteShow(string ID)
    {
        if (isEmpty())
        {
            cout << "List Empty!" << endl;
            return;
        }
        currentNode = headNode;
        while (currentNode != NULL && currentNode->showID != ID)
        {
            currentNode = currentNode->next;
        }
        if (currentNode == NULL)
        {
            cout << "No such Show Found!" << endl;
            return;
        }
        if (currentNode == headNode)
        {
            headNode = currentNode->next;
            if (headNode != NULL)
            {
                headNode->prev = NULL;
            }
        }
        else if (currentNode->next == NULL)
        {
            currentNode->prev->next = NULL;
        }
        else
        {
            currentNode->prev->next = currentNode->next;
            currentNode->next->prev = currentNode->prev;
        }
        delete currentNode;
        currentNode = NULL;
        cout << "Show Deleted Successfully!" << endl;
        size--;
    }

    void displayAllShows()
    {
        if (isEmpty())
        {
            cout << "List Empty!" << endl;
            return;
        }
        currentNode = headNode;
        while (currentNode != NULL)
        {
            cout << currentNode->showName << "  "
                 << currentNode->showID << "  "
                 << currentNode->showPrice << "  "
                 << currentNode->showSeats << "  \n";
            currentNode = currentNode->next;
        }
        cout << endl;
    }

    string getSpecificShow(string ID, char ch)
    {
        if (isEmpty())
        {
            cout << "List Empty!" << endl;
            return "s";
        }
        currentNode = headNode;
        while (currentNode != NULL && currentNode->showID != ID)
        {
            currentNode = currentNode->next;
        }
        if (currentNode == NULL)
        {
            cout << "No such Show Found!" << endl;
            return "s";
        }
        if (ch == 'p')
            return currentNode->showPrice;
        else
            return currentNode->showSeats;
    }
    void updateShow(string id, int tickets)
    {
        currentNode = headNode;
        while (currentNode != NULL && currentNode->showID != id)
        {
            currentNode = currentNode->next;
        }
        currentNode->showSeats = to_string(tickets);
        ExportData();
    }
};
class HollywoodShows
{
private:
    ShowsNode *headNode;
    ShowsNode *currentNode;
    int size;

public:
    HollywoodShows() : size(0), headNode(NULL), currentNode(NULL) { ImportData(); }

    bool isEmpty()
    {
        return headNode == NULL;
    }
    void ExportData()
    {
        ofstream Hollywood;
        Hollywood.open("Hollywood.txt", ios::trunc); // opening file in truncate mode so that original content in replaced
        // exporting Hollywood data
        if (!isEmpty())
        {
            currentNode = headNode;
            while (currentNode != NULL)
            {
                Hollywood << currentNode->showName << ","
                          << currentNode->showID << ","
                          << currentNode->showPrice << ","
                          << currentNode->showSeats << "," << endl;
                currentNode = currentNode->next;
            }
        }
        Hollywood.close();
    }
    void ImportData()
    {
        ifstream Hollywood;
        Hollywood.open("Hollywood.txt", ios::app); // opening in append mode just for personal satisfaction
        while (Hollywood.eof() == 0)
        {
            string Temp[4] = {""}; // initializing array with empty string at every index

            string HollywoodTouple = "";
            getline(Hollywood, HollywoodTouple);
            if (HollywoodTouple == "") // if it is empty row you will skip to next row
            {
                continue;
            }
            int cols = 0;
            string HollywoodField = "";
            for (int j = 0; j < HollywoodTouple.length(); j++) // breaking row that we input into different values
            {
                if (HollywoodTouple[j] != ',') // if , does not occur keep adding character in temp_row
                {
                    HollywoodField += HollywoodTouple[j];
                }
                else
                {
                    Temp[cols] = HollywoodField;
                    cols++;
                    HollywoodField = "";

                    if (cols == 4)
                    {
                        addShow(Temp[0], Temp[2], Temp[3], Temp[1]);
                    }
                }
            }
        }
        Hollywood.close();
    }
    void addShow(string name, string price, string seats, string ID)
    {
        ShowsNode *newNode = new ShowsNode();
        newNode->showName = name;
        newNode->showPrice = price;
        newNode->showSeats = seats;
        newNode->showID = ID;
        newNode->next = NULL;
        newNode->prev = NULL;

        if (!isEmpty())
        {
            currentNode = headNode;
            while (currentNode->next != NULL)
            {
                currentNode = currentNode->next;
            }
            currentNode->next = newNode;
            newNode->prev = currentNode;
        }
        else
        {
            headNode = newNode;
        }
        currentNode = newNode;
        size++;
    }

    void deleteShow(string ID)
    {
        if (isEmpty())
        {
            cout << "List Empty!" << endl;
            return;
        }
        currentNode = headNode;
        while (currentNode != NULL && currentNode->showID != ID)
        {
            currentNode = currentNode->next;
        }
        if (currentNode == NULL)
        {
            cout << "No such Show Found!" << endl;
            return;
        }
        if (currentNode == headNode)
        {
            headNode = currentNode->next;
            if (headNode != NULL)
            {
                headNode->prev = NULL;
            }
        }
        else if (currentNode->next == NULL)
        {
            currentNode->prev->next = NULL;
        }
        else
        {
            currentNode->prev->next = currentNode->next;
            currentNode->next->prev = currentNode->prev;
        }
        delete currentNode;
        currentNode = NULL;
        cout << "Show Deleted Successfully!" << endl;
        size--;
    }

    void displayAllShows()
    {
        if (isEmpty())
        {
            cout << "List Empty!" << endl;
            return;
        }
        currentNode = headNode;
        while (currentNode != NULL)
        {
            cout << currentNode->showName << "  "
                 << currentNode->showID << "  "
                 << currentNode->showPrice << "  "
                 << currentNode->showSeats << "  \n";
            currentNode = currentNode->next;
        }
        cout << endl;
    }

    string getSpecificShow(string ID, char ch)
    {
        if (isEmpty())
        {
            cout << "List Empty!" << endl;
            return "s";
        }
        currentNode = headNode;
        while (currentNode != NULL && currentNode->showID != ID)
        {
            currentNode = currentNode->next;
        }
        if (currentNode == NULL)
        {
            cout << "No such Show Found!" << endl;
            return "s";
        }
        if (ch == 'p')
            return currentNode->showPrice;
        else
            return currentNode->showSeats;
    }
    void updateShow(string id, int tickets)
    {
        currentNode = headNode;
        while (currentNode != NULL && currentNode->showID != id)
        {
            currentNode = currentNode->next;
        }
        currentNode->showSeats = to_string(tickets);
        ExportData();
    }
};

//%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%
void adminChange(int n)
{
    if (n != 1)
    {
        cout << "****************************************\n";
        cout << "%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%\n";
        cout << "\t1. ADD SHOW \n";
        cout << "\t2. DISPLAY ALL SHOWS \n";
        cout << "\t3. REMOVE SHOWS \n";
        cout << "\t0. RETURN \n";
        cout << "****************************************\n";
        cout << "%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%\n";
    }
    else
    {
        cout << "****************************************\n";
        cout << "%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%\n";
        cout << "\t1. ADD EMPLOYEE \n";
        cout << "\t2. DISPLAY EMPLOYEES \n";
        cout << "\t3. DISPLAY A SPECIFIC EMPLOYEE \n";
        cout << "\t4. REMOVE \n";
        cout << "\t0. RETURN \n";
        cout << "****************************************\n";
        cout << "%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%\n";
    }
}
//%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%

class CinemaMangementSystem
{
private:
    EmployeeLinkedList employeeList;
    CartoonShows cartoonList;
    BollywoodShows bollywoodList;
    HollywoodShows hollywoodList;

public:
    CinemaMangementSystem() {}
    void manageShows();
    void employeeManage();
    void addShows();
    void removeShows();
    void displayAllShowsInCinema();
    void buyTickets();
    void BillingCenter();
    void orderBill(char ch);
};
void CinemaMangementSystem::displayAllShowsInCinema()
{
    cout << "Cartoon: \n";
    cartoonList.displayAllShows();
    cout << "BollyWood: \n";
    bollywoodList.displayAllShows();
    cout << "HollyWood: \n";
    hollywoodList.displayAllShows();
}
void CinemaMangementSystem::employeeManage()
{
    string *id = new string;
    string *name = new string;
    string *age = new string;
    string *post = new string;
    char choice;
    do
    {
        adminChange(1);
        choice = getch();
        switch (choice)
        {
        case '0':
            cout << "Return! " << endl;
            break;
        case '1':
            cout << "\nEnter Name: ";
            getline(cin >> ws, *name);
            cout << "\nEnter ID: ";
            getline(cin >> ws, *id);
            cout << "\nEnter age: ";
            getline(cin >> ws, *age);
            cout << "\nEnter post: ";
            getline(cin >> ws, *post);
            employeeList.addEmployee(*name, *id, *age, *post);
            employeeList.ExportData();
            break;
        case '2':
            employeeList.displayAllEmployees();
            break;
        case '3':
            cout << "Enter Employee ID: " << endl;
            getline(cin >> ws, *id);
            employeeList.displaySpecificEmployee(*id);
            break;
        case '4':
            cout << "Enter Employee ID: " << endl;
            getline(cin >> ws, *id);
            employeeList.deleteEmployee(*id);
            employeeList.ExportData();
            break;
        default:
            cout << "ERROR!" << endl;
            break;
        }
    } while (choice != '0');
    // delete id;
    // delete name;
    // delete age;
    // delete post;
}
void CinemaMangementSystem::manageShows()
{

    char choice;
    do
    {
        adminChange(0);
        choice = getch();
        system("cls");
        switch (choice)
        {
        case '0':
            cout << "Return! " << endl;
            break;
        case '1':
            addShows();
            break;
        case '2':
            displayAllShowsInCinema();
            break;
        case '3':
            removeShows();
            break;
        default:
            cout << "ERROR!" << endl;
            break;
        }
    } while (choice != '0');
}
void CinemaMangementSystem::addShows()
{
    string *name = new string;
    string *price = new string;
    string *seat = new string;
    string *id = new string;
    char choice;
    do
    {
        input();
        choice = getch();
        system("cls");
        switch (choice)
        {
        case '0':
            cout << "Return! " << endl;
            break;
        case '1':
            cout << "\nEnter Name: ";
            getline(cin >> ws, *name);
            cout << "\nEnter ID: ";
            getline(cin >> ws, *id);
            cout << "\nEnter price: ";
            getline(cin >> ws, *price);
            cout << "\nEnter seats: ";
            getline(cin >> ws, *seat);
            cartoonList.addShow(*name, *price, *seat, *id);
            cartoonList.ExportData();
            break;
        case '3':
            cout << "\nEnter Name: ";
            getline(cin >> ws, *name);
            cout << "\nEnter ID: ";
            getline(cin >> ws, *id);
            cout << "\nEnter price: ";
            getline(cin >> ws, *price);
            cout << "\nEnter seats: ";
            getline(cin >> ws, *seat);
            bollywoodList.addShow(*name, *price, *seat, *id);
            bollywoodList.ExportData();
            break;
        case '2':
            cout << "\nEnter Name: ";
            getline(cin >> ws, *name);
            cout << "\nEnter ID: ";
            getline(cin >> ws, *id);
            cout << "\nEnter price: ";
            getline(cin >> ws, *price);
            cout << "\nEnter seats: ";
            getline(cin >> ws, *seat);
            hollywoodList.addShow(*name, *price, *seat, *id);
            hollywoodList.ExportData();
            break;
        default:
            cout << "ERROR!" << endl;
            break;
        }
    } while (choice != '0');
    delete name;
    delete id;
    delete price;
    delete seat;
}
void CinemaMangementSystem::removeShows()
{
    string *id = new string;
    char choice;
    do
    {
        input();
        choice = getch();
        system("cls");
        switch (choice)
        {
        case '0':
            cout << "Return! " << endl;
            break;
        case '1':
            cout << "\nEnter ID: ";
            getline(cin >> ws, *id);
            cartoonList.deleteShow(*id);
            cartoonList.ExportData();
            break;
        case '3':
            cout << "\nEnter ID: ";
            getline(cin >> ws, *id);
            bollywoodList.deleteShow(*id);
            bollywoodList.ExportData();
            break;
        case '2':
            cout << "\nEnter ID: ";
            getline(cin >> ws, *id);
            hollywoodList.deleteShow(*id);
            hollywoodList.ExportData();
            break;
        default:
            cout << "ERROR!" << endl;
            break;
        }
    } while (choice != '0');
    delete id;
}
void CinemaMangementSystem::buyTickets()
{
    char choice;
    do
    {
        cout << "\t\t\t****************************************\t\t\t\n";
        cout << "\t\t\t%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%\t\t\t\n";
        cout << "\t\t\t\t\t1.DISPLAY All SHOWS \n";
        cout << "\t\t\t\t\t2.BUY TICKETS \n";
        cout << "\t\t\t\t\t0.Return \n";
        cout << "\t\t\t****************************************\t\t\t\n";
        cout << "\t\t\t%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%\t\t\t\n";
        choice = getch();
        system("cls");
        switch (choice)
        {
        case '1':
            displayAllShowsInCinema();
            break;
        case '2':
            BillingCenter();
            break;
        default:
            cout << "Invalid Input!" << endl;
            break;
        }
    } while (choice != '0');
}
void CinemaMangementSystem::BillingCenter()
{

    char choice;
    do
    {
        input();
        choice = getch();
        switch (choice)
        {
        case '0':
            cout << "Return! " << endl;
            break;
        case '1':
            cartoonList.displayAllShows();
            orderBill('c');
            break;
        case '2':
            hollywoodList.displayAllShows();
            orderBill('h');
            break;
        case '3':
            bollywoodList.displayAllShows();
            orderBill('b');
            break;
        default:
            cout << "ERROR!" << endl;
            break;
        }
    } while (choice != '0');
}
void CinemaMangementSystem::orderBill(char ch)
{
    string name;
    string showID;
    int numTickets;
    string amount;
    string leftTickets;
    cout << "Enter Your Name: " << endl;
    getline(cin >> ws, name);
    cout << "Enter show ID: " << endl;
    getline(cin >> ws, showID);
    cout << "Enter number of Tickets: " << endl;
    cin >> numTickets;
    if (ch == 'c')
    {
        leftTickets = cartoonList.getSpecificShow(showID, 's');
        amount = cartoonList.getSpecificShow(showID, 'p');
    }
    else if (ch == 'h')
    {
        leftTickets = hollywoodList.getSpecificShow(showID, 's');
        amount = hollywoodList.getSpecificShow(showID, 'p');
    }
    else
    {
        leftTickets = hollywoodList.getSpecificShow(showID, 's');
        amount = hollywoodList.getSpecificShow(showID, 'p');
    }
    if (leftTickets == "s" && amount == "s")
    {
        return;
    }
    else if (stoi(leftTickets) < numTickets)
    {
        cout << "Invalid Entry!" << endl;
        return;
    }
    else
    {
        cout << "%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%\n";
        cout << "*********************************************************";
        cout << "\n*********************************************************\n";
        cout << "*                   Your Bill is                        *\n";
        cout << "*********************************************************\n";
        cout << "*********************************************************\n";
        cout << "* " << name << " Booked Show                      *" << endl;
        cout << "* Tickets: " << numTickets << endl;
        cout << "*********************************************************\n";
        cout << "* Your bill is                                " << numTickets * stoi(amount) << " PKR*" << endl;
        cout << "*********************************************************\n";
        cout << "%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%\n";
    }
    if (ch == 'c')
    {
        cartoonList.updateShow(showID, (stoi(leftTickets) - numTickets));
    }
    else if (ch == 'h')
    {
        hollywoodList.updateShow(showID, (stoi(leftTickets) - numTickets));
    }
    else
    {
        bollywoodList.updateShow(showID, (stoi(leftTickets) - numTickets));
    }
}
//%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%
void adminPanel(CinemaMangementSystem &ptr);
void customerPanel(CinemaMangementSystem &ptr);
//%%%%%%%%%%%%%%%Main drive%%%%%%%%%%%%%%%%%%%%
int main()
{
    CinemaMangementSystem manage;
    WELCOMEPAGE();
    cout << " System Run ";
    for (int i = 0; i < 5; i++)
    {
        cout << ".";
        Sleep(500);
    }
    cout << endl;
    char choice;
    do
    {
        system("cls");
        cout << "%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%\n";
        cout << "****************************************\n";
        cout << "\t1. Admin Panel\n";
        cout << "\t2. Customer Panel\n";
        cout << "\t0. Exit\n";
        cout << "****************************************\n";
        cout << "%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%\n";
        choice = getch();
        switch (choice)
        {
        case '0':
            system("cls");
            cout << "%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%\n";
            cout << "****************************************\n";
            cout << "****************************************\n";
            cout << "          Thanks For coming!\n";
            cout << "****************************************\n";
            cout << "****************************************\n";
            cout << "%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%\n";
            break;
        case '1':
            adminPanel(manage);
            break;
        case '2':
            customerPanel(manage);
            break;
        default:
            break;
        }
    } while (choice != '0');

    return 0;
}
//%%%%%%%%%%%%%%%Main drive%%%%%%%%%%%%%%%%%%%%
void adminPanel(CinemaMangementSystem &ptr)
{
    const char *correctPassword = "Mohib Ali";
    const int maxPasswordLength = 100;

    char *password = new char[maxPasswordLength];
    char passCharacter;
    int length = 0;
    int tries = 1;
    do
    {
        system("cls");
        cout << "Enter Password: " << endl;
        length = 0;

        while (true)
        {
            passCharacter = getch();
            if (passCharacter == '\r')
            {
                break;
            }
            password[length++] = passCharacter;
            cout << "*";
        }
        cout << endl;
        password[length] = '\0';
        if (strcmp(password, correctPassword) != 0)
        {
            cout << "\nIncorrect Password! Try again.(Press Enter)" << endl;
            tries++;
            getch();
            system("cls");
        }
    } while (strcmp(password, correctPassword) != 0 && tries <= 3);
    if (strcmp(password, correctPassword) == 0)
    {
        system("cls");
        char choice;
        do
        {
            cout << "****************************************\n";
            cout << "%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%\n";
            cout << "\t1.Manage SHOWS \n";
            cout << "\t2.Manage EMPLOYEE \n";
            cout << "\t0.Return \n";
            cout << "****************************************\n";
            cout << "%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%\n";
            choice = getch();
            system("cls");
            switch (choice)
            {
            case '0':
                cout << "Return! " << endl;
                break;
            case '1':
                ptr.manageShows();
                break;
            case '2':
                ptr.employeeManage();
                break;
            default:
                cout << "Invalid Error!" << endl;
                break;
            }

        } while (choice != '0');
    }
    else
    {
        cout << "%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%\n";
        cout << "\nToo many incorrect attempts." << endl;
        cout << "\tPress Enter to go to Main Menu! " << endl;
        cout << "%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%\n";
        getch();
    }
    delete[] password;
}
void customerPanel(CinemaMangementSystem &ptr)
{
    char choice;
    do
    {
        cout << "****************************************\n";
        cout << "%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%\n";
        cout << "\t1.DISPLAY All SHOWS \n";
        cout << "\t2.BUY TICKETS \n";
        cout << "\t0.Return \n";
        cout << "****************************************\n";
        cout << "%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%\n";
        choice = getch();
        system("cls");
        switch (choice)
        {
        case '1':
            ptr.displayAllShowsInCinema();
            break;
        case '2':
            ptr.buyTickets();
            break;
        default:
            cout << "Invalid Input!" << endl;
            break;
        }
    } while (choice != '0');
}