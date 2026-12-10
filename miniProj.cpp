#include <iostream>
#include <vector>
#include <iomanip>
#include <fstream>
#include <cstring>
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
        bool duplicatedFlag = false;
        do
        {
            cout << "\tEnter in the rental ID : ";
            cin >> rentalID;
            CarRental tmpObj;
            ifstream binFile("data.bin", ios::binary);
            while (binFile.read((char *)&tmpObj, sizeof(tmpObj)))
            {
                if (rentalID == tmpObj.GetRentalID())
                {
                    cout << "ID duplicated" << endl;
                    duplicatedFlag = true;
                    break;
                }
                else
                {
                    duplicatedFlag = false;
                }
            }
        } while (duplicatedFlag);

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
        header();

        cout << "rentalID : " << rentalID << endl;
        cout << "customer name : " << customerName << endl;
        cout << "car model : " << carModel << endl;
        cout << "plate number : " << plateNumber << endl;
        cout << "price per day : " << pricePerDay << endl;
        cout << "rental days : " << rentalDays << endl;
        cout << "Total : " << CalculateTotal() << endl;
        footer();
    }

    int GetRentalID()
    {
        return rentalID;
    }

    auto getCarModel()
    {
        return carModel;
    }

    void Update()
    {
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

    double CalculateTotal()
    {
        return pricePerDay * rentalDays;
    }

    static void header()
    {
        cout << "-----------------------------" << endl;
    }

    static void footer()
    {
        cout << "-----------------------------" << endl;
    }
};

vector<CarRental> vectorData;

void showMenu();
bool readFile();
void addNewRental();
void viewAllRental();
void descSortVector();
void searchRental();
void updateRental();
void deleteRental();
void sortRental();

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
        cout << "========================================" << endl;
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
            searchRental();
            break;
        }

        case '4':
        {
            updateRental();
            break;
        }

        case '5':
        {
            deleteRental();
            break;
        }

        case '6':
        {
            sortRental();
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

    while (File.read((char *)&itemData, sizeof(itemData)))
    {
        vectorData.push_back(itemData);
    }
    File.close();

    return flag;
}

void writeToFile()
{
    ofstream binFile("data.bin", ios::binary | ios::app);
    int index = vectorData.size();
    binFile.write((char *)&vectorData[index - 1], sizeof(vectorData[index - 1]));
    binFile.close();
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
        vectorData.push_back(itemData);
        writeToFile();

        cout << "Add more data? Type [Y] for yes and Type [N] for no" << endl;
        cout << "Enter in your option : ";
        cin >> continueOption;
        flag = ((continueOption == "Y" || continueOption == "y" || continueOption == "yes") ? true : false);
    } while (flag);

    return;
}

void viewAllRental()
{
    if (readFile())
    {
        descSortVector();
        int size = vectorData.size();
        for (int i = 0; i < size; i++)
        {
            vectorData[i].Display();
        }
    }
    else
    {
        cout << "Cannot detect file. Data empty" << endl;
    }
}

void descSortVector()
{

    CarRental tmp;
    int size = vectorData.size();
    for (int i = 0; i < size - 1; i++)
    {
        for (int j = 0; j < size - i - 1; j++)
        {
            if (vectorData[j].GetRentalID() < vectorData[j + 1].GetRentalID())
            {
                tmp = vectorData[j];
                vectorData[j] = vectorData[j + 1];
                vectorData[j + 1] = tmp;
            }
        }
    }
}

void searchRental()
{
    if (readFile())
    {
        char continueSearch;
        int ID;
        bool foundFlag = false;
        do
        {
            cout << "========================================" << endl;
            cout << "                 Search                 " << endl;
            cout << "========================================" << endl;
            cout << "Enter in the ID : ";
            cin >> ID;
            for (CarRental tmpObj : vectorData)
            {
                if (tmpObj.GetRentalID() == ID)
                {
                    tmpObj.Display();
                    foundFlag = !foundFlag;
                    break;
                }
            }
            cout << ((foundFlag) ? "" : "ID not found\n");
            cout << "continue searching? type Y or N : ";
            cin >> continueSearch;
        } while (continueSearch != 'n' && continueSearch != 'N' && continueSearch == 'y' && continueSearch == 'Y');
    }
    else
    {
        cout << "File not found. Data empty" << endl;
    }
}

void updateRental()
{
    if (readFile())
    {
        int ID, size = vectorData.size();
        char continueUpdate;
        do
        {
            bool foundFlag = false;
            cout << "========================================" << endl;
            cout << "                 Update                 " << endl;
            cout << "========================================" << endl;
            cout << "Enter in the ID to update : ";
            cin >> ID;
            for (int i = 0; i < size; i++)
            {
                if (vectorData[i].GetRentalID() == ID)
                {
                    vectorData[i].Display();
                    vectorData[i].Update();
                    ofstream binFile("data.bin", ios::binary);
                    for (CarRental tmpObj : vectorData)
                    {
                        binFile.write((char *)&tmpObj, sizeof(tmpObj));
                    }
                    binFile.close();

                    foundFlag = !foundFlag;
                    break;
                }
            }
            cout << ((foundFlag) ? "Update successfully" : "ID not found") << endl;
            cout << "Continue Updating ? type Y or N : ";
            cin >> continueUpdate;
        } while (continueUpdate != 'n' && continueUpdate != 'N' && continueUpdate == 'y' || continueUpdate == 'Y');
    }
    else
    {
        cout << "File not found. Data empty" << endl;
    }
}

void deleteRental()
{
    if (readFile())
    {
        int ID, size = vectorData.size();
        char continueDelete;
        do
        {
            bool foundFlag = false;
            cout << "========================================" << endl;
            cout << "                 Delete                 " << endl;
            cout << "========================================" << endl;
            cout << "Enter in the ID to delete : ";
            cin >> ID;
            for (int i = 0; i < size; i++)
            {
                if (vectorData[i].GetRentalID() == ID)
                {
                    vectorData.erase(vectorData.begin() + i);
                    ofstream binFile("data.bin", ios::binary);
                    for (CarRental tmpObj : vectorData)
                    {
                        binFile.write((char *)&tmpObj, sizeof(tmpObj));
                    }
                    binFile.close();
                    foundFlag = !foundFlag;
                    break;
                }
            }

            cout << ((foundFlag) ? "Delete successfully" : "ID not found") << endl;
            cout << "Continue Deleting ? type Y or N : ";
            cin >> continueDelete;
        } while (continueDelete != 'n' && continueDelete != 'N' && continueDelete == 'y' || continueDelete == 'Y');
    }
    else
    {
        cout << "File not found. Data empty" << endl;
    }
}

void sortCarModelASC()
{
    if (readFile())
    {

        int size = vectorData.size();
        CarRental tmp;
        for (int i = 0; i < size - 1; i++)
        {
            for (int j = 0; j < size - i - 1; j++)
            {
                if (strcmp(vectorData[j].getCarModel(), vectorData[j + 1].getCarModel()) > 0)
                {
                    tmp = vectorData[j];
                    vectorData[j] = vectorData[j + 1];
                    vectorData[j + 1] = tmp;
                }
            }
        }

        for (CarRental tmpObj : vectorData)
        {
            tmpObj.Display();
        }
    }
    else
    {
        cout << "File not found. Data empty" << endl;
    }
}

void sortCarModelDESC()
{
    if (readFile())
    {

        int size = vectorData.size();
        CarRental tmp;
        for (int i = 0; i < size - 1; i++)
        {
            for (int j = 0; j < size - i - 1; j++)
            {
                if (strcmp(vectorData[j].getCarModel(), vectorData[j + 1].getCarModel()) < 0)
                {
                    tmp = vectorData[j];
                    vectorData[j] = vectorData[j + 1];
                    vectorData[j + 1] = tmp;
                }
            }
        }

        for (CarRental tmpObj : vectorData)
        {
            tmpObj.Display();
        }
    }
    else
    {
        cout << "File not found. Data empty" << endl;
    }
}

void sortRental()
{
    char op;
    do
    {
        cout << "========================================" << endl;
        cout << "                 Sort                   " << endl;
        cout << "========================================" << endl;
        cout << "1. Sort by car model (ASC)" << endl;
        cout << "2. Sort by car model (DESC)" << endl;
        cout << "3. BACK" << endl;
        cout << "Enter in your option : ";
        cin >> op;
        switch (op)
        {
        case '1':
        {
            sortCarModelASC();
            break;
        }
        case '2':
        {
            sortCarModelDESC();
            break;
        }
        case '3':
        {
            return;
        }
        default:
            cout << "Invalid option" << endl;
        }
    } while (op != '3');
}