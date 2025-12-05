/**
 * @file Fractional_Knapsack.cpp
 * @author Yehya
 * @brief Implementation of the Fractional Knapsack problem using a greedy approach.
 * @date 2025-12-05
 */

#include <iostream>
#include <vector>
#include <iomanip>
#include <string>
#include <fstream>
#include <tuple>
#include <algorithm>

using namespace std;

int main()
{
	// Initializing weights/values (simplified for this exercise)
	vector<int> arr{ 11, 2, 3, 4, 5 };
	int total = 10; // Capacity of the knapsack

	// Sorting the array to pick smallest elements first (Greedy choice)
	sort(arr.begin(), arr.end());

	cout << "Initial Array: ";
	for (auto n : arr) {
		cout << n << " ";
	}
	cout << "\n";

	for (int i = 0; i < arr.size(); i++)
	{
		// If the current item fits entirely, take it
		if (total - arr[i] >= 0) {
			int tempTotal = total;
			total -= arr[i];
			// Logic to update the array element to reflect it's fully taken (simplified logic here)
			arr[i] = arr[i] - (tempTotal - (tempTotal - arr[i])); 
			tempTotal = total;
		}
		// If the current item doesn't fit entirely, we would take a fraction
		// In this specific implementation, it seems to be handling a specific variation or just simple subtraction
		else if(total - arr[i] < 0)
		{
			int tempArrElement = arr[i];
			arr[i] -= total;
			total = total - (tempArrElement - (tempArrElement - total));
			tempArrElement = arr[i];
		}
	}

	cout << "Processed Array: ";
	for (auto n : arr) {
		cout << n << " ";
	}
	cout << "\n";
	cout << "Remaining Capacity = " << total << endl;
	
	return 0;
}

