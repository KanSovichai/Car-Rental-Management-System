#include <iostream>
#include <vector>
#include <iomanip>
#include <fstream>
using namespace std;

class CarRental
{
private:
    int rentalID, rentalDays;
    double pricePerDay;
    char customerName[30], carModel[30], plateNumber[15];

public:
    void Input()
    {
        cout << "\tEnter in the rental ID : ";
        cin >> rentalID;
        cout << "\tEnter in the customer name : ";
        cin >> customerName;
        cout << "\tEnter in the car model : ";
        cin >> carModel;
        cout << "\tEnter in the plate number : ";
        cin >> plateNumber;
        cout << "\tEnter in the price per day : ";
        cin >> pricePerDay;
        cout << "\tEnter in the rental day(s) : ";
        cin >> rentalDays;
    }

    void Display()
    {
        cout << fixed << setprecision(2);
        cout << "rentalID : " << rentalID << endl;
        cout << "customer name : " << customerName << endl;
        cout << "car model : " << carModel << endl;
        cout << "plate number : " << plateNumber << endl;
        cout << "price per day : " << pricePerDay << endl;
        cout << "rental days : " << rentalDays << endl;
        cout << "Total : " << pricePerDay * rentalDays << endl << endl;
    }

    void SetRentalID(int rentalID)
    {
        this->rentalID = rentalID;
    }

    int GetRentalID()
    {
        return rentalID;
    }

    void SetRentalDays(int rentalDays)
    {
        this->rentalDays = rentalDays;
    }

    int GetRentalDays()
    {
        return rentalDays;
    }

    void SetPricePerDay(int pricePerDay)
    {
        this->pricePerDay = pricePerDay;
    }

    double GetPricePerDay()
    {
        return pricePerDay;
    }

    void Update()
    {
    }

    double CalculateTotal()
    {
        return 0;
    }

    static void header()
    {
    }

    static void footer()
    {
    }
};

vector<CarRental> vectorData;

void showMenu();
bool readFile();
void addNewRental();
void viewAllRental();

int main()
{
    showMenu();

    return 0;
}

void showMenu()
{

    
    char op;
    do
    {
        char op;cout << "========================================" << endl;
        cout << "     CAR RENTAL MANAGEMENT SYSTEM       " << endl;
        cout << "========================================" << endl;
        cout << "\t1. Add New Rental" << endl;
        cout << "\t2. View All Rental" << endl;
        cout << "\t3. Search Rental" << endl;
        cout << "\t4. Update Rental" << endl;
        cout << "\t5. Delete Rental" << endl;
        cout << "\t6. Sort Rental" << endl;
        cout << "\t7. Exit Rental" << endl;
        cout << "========================================" << endl;
        cout << "Enter in your option : ";
        cin >> op;
        switch (op)
        {
        case '1':
        {
            addNewRental();

            break;
        }

        case '2':
        {
            viewAllRental();
            break;
        }

        case '3':
        {

            break;
        }

        case '4':
        {

            break;
        }

        case '5':
        {

            break;
        }

        case '6':
        {

            break;
        }

        case '7':
        {
            system("cls");
            cout << "Thank you for using Car Rental Management System";
            break;
        }

        default:
            cout << "Invalid Option!" << endl;
            break;
        }
    } while (op != '7');
}

bool readFile()
{
    ifstream File("data.bin");
    bool flag = false;
    if (File.is_open())
    {
        flag = !flag;
    }

    CarRental itemData;
    vectorData.clear();

    while (File.read((char *)&itemData, sizeof(itemData)));
    {
        vectorData.push_back(itemData);
    }
    File.close();
    
    return flag;
}
void writeToFile(CarRental itemData)
{
    ofstream binFile("data.bin", ios::binary | ios::app);
    binFile.write((char *)&itemData, sizeof(itemData));
    binFile.close();
    vectorData.push_back(itemData);
}

void createFile()
{
    ofstream binFile("data.bin", ios::binary | ios::app);
}

void addNewRental()
{
    if (!readFile())
    {
        ifstream binFile("data.bin", ios::binary | ios::app);
    }
    bool flag = false;
    string continueOption;
    
    do
    {
        
        CarRental itemData;
        itemData.Input();
        writeToFile(itemData);

        cout << "Add more data? Type [Y] for yes and Type [N] for no" << endl;
        cout << "Enter in your option : ";
        cin >> continueOption;
        flag = ((continueOption == "Y" || continueOption == "y" || continueOption == "yes") ? true : false);
    } while (flag);

    return;
}


void viewAllRental(){
    if(readFile()){
        int size = vectorData.size();
        for (int i = 0; i < size; i++)
        {
            cout << size << endl;
            vectorData[i].Display();
        }
    }
    else{
        cout << "Cannot detect file. Data empty" << endl;
    }
}