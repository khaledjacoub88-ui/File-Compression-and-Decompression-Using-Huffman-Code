#include<iostream>//for input and output
#include<fstream>//for openning and reading files
#include<iomanip>//for foramatting output
#include<cctype>//checking if character is printabe
#include<string>//working with filenames

using namespace std;

class FrequencyTable 
{
private:
	int frequency[256];
	long long totalBytes;
public:
	FrequencyTable() //Constructor
	{
		totalBytes = 0;
		ClearFrequencyTable();//Calling Function
	}
	void ClearFrequencyTable()
	{
		for (int i = 0;i < 256;i++)
		{
			frequency[i] = 0;
		}
		totalBytes = 0;
	}
};