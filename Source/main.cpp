#include "../Include/data_loader.h"
#include <iostream>

using namespace std;

int main()
{
    DataLoader dataset;
    
    // Load the CSV file
    if (dataset.loadcsv("Dataset/Cleveland Data.csv"))
    {
        dataset.displaydata();
    }
    else
    {
        cout << "\nDataset loading failed!" << endl;
    }

    return 0;
}