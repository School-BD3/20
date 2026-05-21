#include <iostream>
#include <vector>
#include <map>
#include <algorithm>
#include <iomanip>
#include <limits>

using namespace std;

int getSampleSize()
{
    int n;

    while (true)
    {
        cout << "Enter sample size: ";

        if (!(cin >> n))
        {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Invalid input. Try again.\n";
            continue;
        }

        if (n <= 0 || n > 1000)
        {
            cout << "Sample size must be between 1 and 1000.\n";
            continue;
        }

        return n;
    }
}

double getNumber(int index)
{
    double value;

    while (true)
    {
        cout << "Enter value #" << index + 1 << ": ";

        if (!(cin >> value))
        {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Invalid input. Try again.\n";
            continue;
        }

        return value;
    }
}

int main()
{
    cout << fixed << setprecision(2);

    int n = getSampleSize();

    vector<double> sample(n);

    cout << "\n--- Input Sample ---\n";

    for (int i = 0; i < n; i++)
    {
        sample[i] = getNumber(i);
    }

    vector<double> variationSeries = sample;

    sort(variationSeries.begin(), variationSeries.end());

    map<double, int> frequencies;

    for (double value : sample)
    {
        frequencies[value]++;
    }

    cout << "\n--- Variation Series ---\n";

    for (double value : variationSeries)
    {
        cout << value << " ";
    }

    cout << "\n\n--- Statistical Distribution ---\n";

    cout << left
        << setw(10) << "Value"
        << setw(10) << "Freq"
        << setw(15) << "RelFreq" << endl;

    for (const auto& pair : frequencies)
    {
        double relativeFrequency = static_cast<double>(pair.second) / n;

        cout << setw(10) << pair.first
            << setw(10) << pair.second
            << setw(15) << relativeFrequency
            << endl;
    }

    cout << "\n--- Relative Frequency Polygon Points ---\n";

    for (const auto& pair : frequencies)
    {
        double relativeFrequency = static_cast<double>(pair.second) / n;

        cout << "("
            << pair.first
            << ", "
            << relativeFrequency
            << ")"
            << endl;
    }

    cout << "\n--- Empirical Distribution Function ---\n";

    double cumulative = 0.0;

    for (const auto& pair : frequencies)
    {
        cumulative += static_cast<double>(pair.second) / n;

        cout << "F(x) = "
            << cumulative
            << " for x <= "
            << pair.first
            << endl;
    }

    return 0;
}