#include "../Include/data_loader.h"
#include <sstream>

DataLoader::DataLoader()
{
    RowCount = 0;
    ColumnCount = 0;
}

bool DataLoader::loadcsv(const string& filename)
{
    ifstream file(filename);

    if (!file.is_open())
    {
        cout << "\nError: Unable to open the file: "
             << filename;

        return false;
    }

    string line, value;

    if (!getline(file, line))
    {
        cout << "\nError: CSV file is empty." << endl;
        file.close();
        return false;
    }

    stringstream ss(line);

    while (getline(ss, value, ','))
    {
        if (ColumnCount >= MaxColumns)
        {
            cout << "\nError: Too many columns in CSV." << endl;
            file.close();
            return false;
        }

        Headers[ColumnCount] = value;
        ColumnCount++;
    }

    while (getline(file, line))
    {
        if (RowCount >= MaxRows)
        {
            cout << "\nError: Dataset exceeds maximum row capacity.";
            file.close();
            return false;
        }

        stringstream ss(line);
        int col = 0;

        while (getline(ss, value, ','))
        {
            if (col >= ColumnCount)
            {
                cout << "\nError: Inconsistent number of columns.";

                file.close();
                return false;
            }

            Columns[col][RowCount] = value;
            col++;
        }

        if (col != ColumnCount)
        {
            cout << "\nError: Incomplete row in CSV.";
            file.close();
            return false;
        }

        RowCount++;
    }

    file.close();

    cout << "\nCSV file loaded successfully!";
    cout << "\nTotal records: " << RowCount;
    cout << "\nTotal columns: " << ColumnCount;

    return true;
}

void DataLoader::displaydata()
{
    cout <<"\n=================================";
    cout << "\n    THE DATA IS AS FOLLOWS      ";
    cout <<"\n=================================" << endl;

    for (int i = 0; i < MaxColumns; i++)
    {
        cout << Headers[i] << "\t";
    }
    
    cout << endl;

    for (int i = 0; i < MaxRows; i++)
    {
        for (int j = 0; j < MaxColumns; j++)
        {
            cout << Columns[j][i] << "\t";
        }
        
        cout << endl;
    } 
}