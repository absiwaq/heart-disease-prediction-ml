
#ifndef DATA_LOADER_H
#define DATA_LOADER_H

#include <iostream>
#include <fstream>
#include <string>

using namespace std;

class DataLoader
{
    public:

    static const int MaxRows = 303;
    static const int MaxColumns = 14;

    private:

    string Headers[MaxColumns];
    string Columns[MaxColumns][MaxRows];

    int RowCount;
    int ColumnCount;

    public:

    DataLoader();

    bool loadcsv(const string& filename);
    void displaydata();

    string (*getData())[MaxRows]
    {
        return Columns;
    }

    int getRowCount()
    {
        return RowCount;
    }

    int getColumnCount()
    {
        return ColumnCount;
    }

};

#endif