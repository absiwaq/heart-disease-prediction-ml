#ifndef DATA_LOADER_H
#define DATA_LOADER_H

#include <iostream>
#include <fstream>
#include <string>

using namespace std;

class DataLoader
{
    private:
    
    static const int MaxRows = 303; 
    static const int MaxColumns = 14; 

    string Headers[MaxColumns];
    string Columns[MaxColumns][MaxRows];

    int RowCount;
    int ColumnCount;

    public:

    DataLoader();

    bool loadcsv(const string& filename);
    void displaydata();

};

#endif