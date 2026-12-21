#ifndef PREPROCESSING_H
#define PREPROCESSING_H

#include <string>
#include "data_loader.h"

using namespace std;

constexpr int Columns = DataLoader::MaxColumns;
constexpr int Rows = DataLoader::MaxRows;

class PreProcessing
{
    private:

    float DataSet[Columns][Rows];

    int RowCount;
    int ColumnCount;

    public:

    PreProcessing(string data[Columns][Rows], int rows, int columns);

    void replaceNaNWithMedian(int column);
    void replaceNaNWithMode(int column);
    void displaydata();
};

#endif
