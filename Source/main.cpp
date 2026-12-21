#include "../Include/data_loader.h"
#include "../Include/preprocessing.h"

#include <iostream>

using namespace std;

int main()
{
    DataLoader data;

    // Load CSV file
    if (data.loadcsv("Dataset/Cleveland Data.csv"))
    {
        // Pass loaded data to PreProcessing
        PreProcessing dataset(
            data.getData(),
            data.getRowCount(),
            data.getColumnCount()
        );

        // ca = column 11: median imputation
        dataset.replaceNaNWithMedian(11);
        // thal = column 12: mode imputation
        dataset.replaceNaNWithMode(12);

        data.displaydata();
        cout << "\nThe Parsed data is as follows" << endl;
        dataset.displaydata();
    }
    else
    {
        cout << "\nDataset loading failed!" << endl;
    }

    return 0;
}