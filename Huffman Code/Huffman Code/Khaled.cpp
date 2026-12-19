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

	int ReadFile(string filename)
	{
		ifstream input(filename, ios::binary);//openning the file in binary mode
		if (!input.is_open())//if file couldn't be openned
			return -1;

		ClearFrequencyTable();//Calling this func. to clear the freq table

		char ch;
		while (input.get(ch))//while getting values
		{
			unsigned char value = static_cast<unsigned char>(ch);
			frequency[value]++;
			totalBytes++;
		}
		if (input.bad())//if there is a file error
		{
			input.close();
			return -2;
		}
		input.close();
		return 1;
	}
};