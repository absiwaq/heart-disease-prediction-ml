#include "../Include/preprocessing.h"

#include <iostream>
#include <string>
#include <cmath>

using namespace std;

PreProcessing::PreProcessing(string data[Columns][Rows], int rows, int columns)
{
    RowCount = rows;
    ColumnCount = columns;

    for (int i = 0; i < RowCount; i++)
    {
        for (int j = 0; j < ColumnCount; j++)
        {
            if (data[j][i].empty() || data[j][i] == "?")
            {
                DataSet[j][i] = NAN;
            }
            else
            {
                try
                {
                    size_t pos;
                    DataSet[j][i] = stof(data[j][i], &pos);

                    if (pos != data[j][i].length())
                    {
                        DataSet[j][i] = NAN;
                    }
                }
                catch (invalid_argument&)
                {
                    DataSet[j][i] = NAN;
                }
                catch (out_of_range&)
                {
                    DataSet[j][i] = NAN;
                }
            }
        }
    }
}

void PreProcessing::replaceNaNWithMedian(int column)
{
    float values[Rows];
    int count = 0;

    // Collect valid values
    for (int i = 0; i < RowCount; i++)
    {
        if (!isnan(DataSet[column][i]))
        {
            values[count] = DataSet[column][i];
            count++;
        }
    }

    if (count == 0)
        return;

    // Sort values
    for (int i = 0; i < count - 1; i++)
    {
        for (int j = 0; j < count - i - 1; j++)
        {
            if (values[j] > values[j + 1])
            {
                float temp = values[j];
                values[j] = values[j + 1];
                values[j + 1] = temp;
            }
        }
    }

    // Calculate median
    float median;

    if (count % 2 == 0)
    {
        median = (values[count / 2 - 1] + values[count / 2]) / 2.0f;
    }
    else
    {
        median = values[count / 2];
    }

    // Replace missing values
    for (int i = 0; i < RowCount; i++)
    {
        if (isnan(DataSet[column][i]))
        {
            DataSet[column][i] = median;
        }
    }
}

void PreProcessing::replaceNaNWithMode(int column)
{
    int maxCount = 0;
    float mode = 0;

    // Find the most frequent value
    for (int i = 0; i < RowCount; i++)
    {
        if (isnan(DataSet[column][i]))
            continue;

        int count = 0;

        for (int j = 0; j < RowCount; j++)
        {
            if (!isnan(DataSet[column][j]) &&
                DataSet[column][i] == DataSet[column][j])
            {
                count++;
            }
        }

        if (count > maxCount)
        {
            maxCount = count;
            mode = DataSet[column][i];
        }
    }

    if (maxCount == 0)
        return;

    // Replace missing values
    for (int i = 0; i < RowCount; i++)
    {
        if (isnan(DataSet[column][i]))
        {
            DataSet[column][i] = mode;
        }
    }
}

void PreProcessing::displaydata()
{
    for (int i = 0; i < RowCount; i++)
    {
        for (int j = 0; j < ColumnCount; j++)
        {
            if (isnan(DataSet[j][i]))
            {
                cout << "?";
            }
            else
            {
                cout << DataSet[j][i];
            }

            cout << "\t";
        }

        cout << endl;
    }
}