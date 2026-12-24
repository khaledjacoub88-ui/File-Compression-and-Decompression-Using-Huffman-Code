#include<iostream>//for input and output
#include<fstream>//for openning and reading files
#include<iomanip>//for foramatting output
#include<cctype>//checking if character is printable
#include<string>//working with filenames
#include<cstdio>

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

	void DisplayFrequencyTable() const // Display the frequency table
	{
		cout << "Charchter , Frequency"; // print the table headings

		for (int i = 0; i < 256; i++) // loop for all posible bytes
		{
			if (frequency[i] > 0) // check if this byte appeared in the file
			{
				if (isprint(i)) // check if the byte can be printable or not 
					cout << static_cast<char>(i); // print char
				else
					cout << "ASCII " << i; // print numerical value 

				cout << "\t\t" << frequency[i] << endl; // will always print how many times byte appears
			}
		}

		cout << "Total bytes: " << totalBytes << endl; // print total number of bytes
	}

	long long GetTotalBytes() // to access the the total bytes in the private class
	{
		return totalBytes;
	}

	int GetFrequency(int index) // to access the frequency in the private class
	{
		if (index < 0 || index >= 256) // check if file is outside the range or not
			return -1;

		return frequency[index];
	}
};


	struct Node
	{
		unsigned char character; // make sure all positive
		int frequency;

		Node* left;
		Node* right;

		bool active; // make sure no combined again

		Node(unsigned char ch, int freq) // Node constructor
		{
			character = ch;
			frequency = freq;

			left = NULL;
			right = NULL;

			active = true; // Can be combined
		}
	};


	class HuffmanTree
	{
	private:
		Node* root;
		Node* nodes[511]; // leaf + parent = 511 leaf= 256 and parent= 255
		int nodeCount; 
	

		void DeleteTree(Node* current) // free the heap after allocation using recursion
		{
			if (current == NULL)
				return;

			DeleteTree(current->left);
			DeleteTree(current->right);
			delete current; // delete root
		}

	public:
		HuffmanTree() // Constructor
		{
			root = NULL;
			nodeCount = 0;

			for (int i = 0;i < 511; i++)
			{
				nodes[i] = NULL;
			}
		}

		void CreateLeafNode(FrequencyTable& table) //create a leaf node for evey counter appear in file
		{
			for (int i = 0;i < 256;i++)
			{
				int freq = table.GetFrequency(i);//it asks how many times does the character appear ar index
			
				if (freq > 0)
				{
					nodes[nodeCount] = new Node(static_cast<unsigned char>(i), freq);//creating node for every character
					nodeCount++;
				}
			}
		}

		void FindTwoSmallest(int& first, int& second)//function to get two nodes with smallest frequencies.
		{
			//initiallising first and second smallest values.
			first = -1;
			second = -1;

			for (int i = 0;i < nodeCount;i++)//loop through the array
			{
				if (nodes[i]->active == false)//if this node has been combined before.
					continue;//skip
				if (first == -1 || nodes[i]->frequency < nodes[first]->frequency)//have we selected the 1st node? and is the current node's freq. < 1st node's freq?
				{
					second = first;
					first = i;
				}
				else if (second == -1 || nodes[i]->frequency < nodes[second]->frequency)//have we selected the 2nd node? and is the current node's freq. < 2nd node's freq?
				{
					second = i;
				}
			}
		}

		void BuildTree(FrequencyTable& table)
		{
			CreateLeafNode(table);
			int activeCount = nodeCount;

			while(activeCount>1) // to combine every two childern until the parent which is 1
			{
				int first, second;
				
				FindTwoSmallest(first, second);
				if (first == -1 || second == -1)
					return;

				Node* parent = new Node(0, nodes[first]->frequency + nodes[second]->frequency);

				parent->left = nodes[first]; //B
				parent->right = nodes[second]; //N
				
				// to not combine them again
				nodes[first]->active = false; 
				nodes[second]->active = false;

				nodes[nodeCount] = parent; // last nodeCount= parent
				nodeCount++;
				activeCount--; // the active count becomes parent and one combined root
			}

			for (int i = 0; i < nodeCount; i++)
			{
				if (nodes[i]->active == true)
				{
					root = nodes[i]; // last root which is parent 
					break; // to get from the code after we know the parent
				}
			}
		}

		Node* GetRoot()
		{
			return root;
		}

		~HuffmanTree() // Destructor that is called after the main ends and object is destroyed
		{
			DeleteTree(root);
		}
	};

	class HuffmanCodes
	{
	private:
		string codes[256];

		void GenerateCodesRecursive(Node* current, string code)//generate binary code to every char. move left -> 0, move right -> 1.
		{
			if (current == NULL)//if current node is empty
				return;

			if (current->left == NULL && current->right == NULL)
			{
				if (code == "")
					code = "0";

				codes[current->character] = code;
				return;
			}
			GenerateCodesRecursive(current->left, code + "0");
			GenerateCodesRecursive(current->right, code + "1");
		}

	public:
		HuffmanCodes() //Constructor
		{
			for (int i = 0; i < 256;i++)
			{
				codes[i] = "";
			}
		}

		void GenerateCodes(Node* root)//This function will be used in main to generate all Huffman Codes
		{
			if (root == NULL) //if there is no root
				return;

			if (root->left == NULL && root->right == NULL)//if there is a root (only 1 character exists)
			{
				codes[root->character] = "0";//Assign the only character in the tree to code "0"
				return;
			}

			GenerateCodesRecursive(root, "");//calling the func. we made to generate huffman codes.
		}
		string GetCode(unsigned char character)
		{
			return codes[character];
		}

		void DisplayCodes()
		{
			cout << "\nCharacter	Huffman Code\n";
			cout << "----------------\n";
			for (int i = 0;i < 256;i++)
			{
				if (codes[i] != "")
				{
					if (isprint(i))
						cout << static_cast<char>(i);
					else
						cout << "ASCII" << i;

					cout << "\t" << codes[i] << endl;
				}
			}
		}
	};

	class FileCompressor
	{
	private:
		HuffmanCodes huffmanCodes;

	public:
		//Constructor
		FileCompressor(HuffmanCodes codes)
		{
			huffmanCodes = codes;
		}

		bool SaveCodingInformation(string codFilename, long long totalBytes) //Save file as .cod to use it in the decompressor
		{
			ofstream codFile(codFilename, ios::binary);

			if (!codFile.is_open())
				return false;
			codFile << totalBytes << endl;

			for (int i = 0;i < 256;i++)
			{
				string code = huffmanCodes.GetCode(static_cast<unsigned char>(i));

				if (code != "")
				{
					codFile << i << " " << code << endl;
				}
			}
			codFile.close();
			return true;
		}

		//writing compressed data
		bool WriteCompressedData(string inputFilename, string outputFilename)
		{
			ifstream input(inputFilename, ios::binary);//read the original file
			ofstream output(outputFilename, ios::binary);//write the compressed file
			
				if (!input.is_open() || !output.is_open())//if input and output files failed to be openned
				{
					cout << "Error openning files." << endl;//error message
					return false;
				}

			unsigned char byte = 0;
			int bitCount = 0;
			char ch;

			while (input.get(ch))//while getting characters
			{
				unsigned char character = static_cast<unsigned char>(ch);
				string code = huffmanCodes.GetCode(character);

				if (code == "")//if there is no code
				{
					input.close();//close input file
					output.close();//close output file
					return false;
				}
				for (int i = 0; i < code.length(); i++)//loop through the huffman code
				{
					byte = byte << 1;//shift bits left

					if (code[i] == '1')//if current bit is 1
						byte = byte | 1;//we add 1 to the last bit added (0), else leave it 0

					bitCount++;//increase number of bits collected

					if (bitCount == 8)//once we have 8 bits
					{
						output.put(static_cast<char>(byte));//write the byte into the compressed file

						byte = 0;//reset byte to 0
						bitCount = 0;//reset bitCount to 0
					}
				}
			}
			//checking if bytes is less than 8
			if (bitCount > 0)
			{
				byte = byte << (8 - bitCount);//add the remaining bits to complete the byte
				output.put(static_cast<char>(byte));//output
			}

			bool success;
			if (!input.bad() && output.good())//if input and output with no errors
			{
				success = true;
			}
			else
			{
				success = false;
			}
			
			input.close();//close input file
			output.close();//close output file

			return success;
		}

		// Main compression functions
		bool CompressFile(string inputFilename, string compressedFilename, string codFilename, long long totalBytes)
		{
			cout << "\nStarting compression" << endl;

			if (!SaveCodingInformation(codFilename, totalBytes))
			{
				cout << "Error saving coding information!" << endl;
				return false;
			}

			if (!WriteCompressedData(inputFilename, compressedFilename))
			{
				cout << "Error writing compressed file!" << endl;
				return false;
			}

			cout << "Compressed completed successfully!" << endl;

			return true;
		}	
	};


	struct DecodingNode
	{
		unsigned char character;

		bool isLeaf;

		DecodingNode* left;
		DecodingNode* right;

		DecodingNode()
		{
			character = 0;
			isLeaf = false;
			left = NULL;
			right = NULL;
		}
	};

	//Decompression
	class FileDecompressor
	{


	private:

		DecodingNode* root;
		string codes[256];
		long long totalBytes;


	public:
		//Constructor
		FileDecompressor()
		{
			root = NULL;
			totalBytes = 0;

			for (int i = 0; i < 256;i++)
			{
				codes[i] = "";
			}
		}
		//Destructor
		~FileDecompressor()
		{
			DeleteTree(root);
		}
		
		void DeleteTree(DecodingNode* node)//Function to Delete the entire Tree
		{
			if (node == NULL)
				return;
			DeleteTree(node->left);
			DeleteTree(node->right);

			delete node;
		}

		//Function to Load Huffman Coding info. from .cod file and build the decoding tree
		bool LoadCodingInformation(string codFilename)
		{

			ifstream codFile(codFilename);//Open .cod file

			if (!codFile.is_open())//if file is not openned
			{
				cout << "Error while openning .cod file" << endl;
				return false;
			}

			//Clear previous information
			for (int i = 0; i < 256;i++)
			{
				codes[i] = "";
			}
			totalBytes = 0;

			//Reading Original file size
			if(!(codFile >> totalBytes) || totalBytes < 0)
			{
				codFile.close();
				return false;
			}

			//Read characcter numbers and Huffman Codes
			int characterNumber;
			string code;

			while (codFile >> characterNumber >> code)
			{
				//checking if charcter number is valid
				if (characterNumber < 0 || characterNumber > 255)
				{
					codFile.close();
					return false;
				}

				//checking if character already has a code
				if (codes[characterNumber] != "")
				{
					codFile.close();
					return false;
				}

				//cheacking that code contains only 0 and 1
				for (int i = 0;i < code.length();i++)
				{
					if (code[i] != '0' && code[i] != '1')
					{
						codFile.close();
						return false;
					}
				}
				codes[characterNumber] = code;

				//store the Huffman Code
				bool success = codFile.eof();//success = true if the end of file reached

				codFile.close();

				if (!success)
					return false;

				//Build the Decoding tree
				return BuildDecodingTree();
			}
		}

		//Buid the decoding tree
		bool BuildDecodingTree()
		{
			DeleteTree(root);
			root = new DecodingNode();

			bool foundCode = false;

			for (int i = 0;i < 256;i++)
			{
				if (codes[i] == "")// check if the code is empty
					continue;

				foundCode = true;

				DecodingNode* current = root;

				for (int j = 0; j < codes[i].length(); j++)// check every byte itself
				{
					if (current->isLeaf)//check that it is last leaf and nothing after it
					{
						DeleteTree(root);
						root = NULL;
						return false;
					}

					if (codes[i][j] == '0')// check if that code is 0 so it cant move right agian
					{
						if (current->left == NULL)
						{
							current->left = new DecodingNode();
						}
						current = current->left;
					}
					else
					{
						if (current->right == NULL)// check if that code is 0 so it cant move left agian
						{
							current->right = new DecodingNode();
						}
						current = current->right;
					}
				}

				if (current->isLeaf || current->left != NULL || current->right != NULL)//check if that is the end of tree so no huffman can be after other huffman
				{
					DeleteTree(root);
					root = NULL;
					return false;
				}
				current->character = static_cast<unsigned char>(i);
				current->isLeaf = true;
			}

			if (!foundCode)//check if the file is found
			{
				DeleteTree(root);
				root = NULL;
				return totalBytes == 0;
			}
			return true;
		}

		//Decompress the compressed file
		bool DecompressedFile(string compressedFilename, string outputFilename)
		{
			if (totalBytes == 0)
			{
				ofstream emptyOutput(outputFilename, ios::binary);// check on write the output 

				if (!emptyOutput.is_open())
					return false;

				emptyOutput.close();
				return true;
			}

			if (root == NULL)
				return false;

			if (root->isLeaf)
			{
				cout << "Invalid decoding tree" << endl;
				return false;
			}

			ifstream input(compressedFilename, ios::binary);
			ofstream output(outputFilename, ios::binary);

			if (!input.is_open() || !output.is_open())//check on one file if any file have problem we will close all the files even if it is working
			{
				cout << "Error openening files" << endl;

				if (input.is_open())
					input.close();
				if (output.is_open())
					output.close();

				return false;
			}

			DecodingNode* current = root;
			long long decodedBytes = 0;
			char ch;

			while (decodedBytes < totalBytes && input.get(ch))//While loop stops when the file is all read as the decodedBytes =totalBytes
			{
				unsigned char byte = static_cast<unsigned char>(ch);

				//Read all 8 bits and shifting right from MSF
				for (int i = 7; i >= 0;i--)//reversing the for loop as we decompress from dwon to up
				{
					if (decodedBytes >= totalBytes)
						break;

					int bit = (byte >> i) & 1; //shift right and check weather it is 0 or 1
					
					if (bit == 0)
					{
						current = current->left;
					}
					else
					{
						current = current->right;
					}

					if (current == NULL) //check weather the it has reached the end of tree
					{
						input.close();
						output.close();
						return false;
					}
				}

				//A complete character was found
				if (current->isLeaf)
				{
					output.put(static_cast<char> (current->character));
					decodedBytes++;
					current = root;
				}
			}

			bool success = true; //return success and check it
			if (decodedBytes != totalBytes)
			{
				success = false;
			}
			if (current != root)
			{
				success = false;
			}
			if (input.bad())
			{
				success = false;
			}
			if (!output.good())
			{
				success = false;
			}

			input.close();
			output.close();

			return success;
		}
	};

	//Function to Get File Size
	static long long GetFileSize(string filename)
	{
		ifstream file(filename, ios::binary);//open the file and read

		if (!file.is_open())//if file not openned
			return -1;

		file.seekg(0, ios::end);//seekg: moves the reading poisition to the end of file and we used 0 bec it move 0 positions from end of file

		long long size = file.tellg();//tellg used to tell us the current reading position
		file.close();
		return size;
	}

	//Bonus Task 1:
	//1. Compression
	class RecursiveCompressor
	{
	private:

		const int MAX_ROUNDS = 5;//initialising no. of maximum rounds
		//function to compress one round only
		bool CompressOneRound(string inputFilename, string compressedFilename, string codFilename)
		{
			FrequencyTable table;//creating object from frequency table class

			int result = table.ReadFile(inputFilename);//reading input file to calculate characters frequencies
			
			if (result != 1)//if there is an error in result
			{
				cout << "Error in reading the input file!" << endl;
				return false;
			}

			HuffmanTree tree;//object from huffman tree class

			tree.BuildTree(table);//Building tree by calling function we made before

			HuffmanCodes codes;

			codes.GenerateCodes(tree.GetRoot());//Generating huffman codes by starting from the root of tree

			FileCompressor compressor(codes);//creating file compressor object and pass the generated huffman codes to it

			return compressor.CompressFile(inputFilename, compressedFilename, codFilename, table.GetTotalBytes());//Calling CompressFile function
		}

	public:
		bool CompressFile(string inputFilename, string baseName)//function return true if process succeed else return false
		{
			cout << "\nrecursive compression..." << endl;//display message

			string firstCompressed = baseName + ".r1.com";//creating filename for the first compressed file
			string firstCod = baseName + ".r1.cod";//creating coding information filename for the first round

			if (!CompressOneRound(inputFilename, firstCompressed, firstCod))//if file not compressed
			{
				return false;
			}

			int successfulRounds = 1;//counter for successful round (started with one because the first round has already succeded)
			string previousFile = firstCompressed;//initallising previous file to first file we compressed

			for (int round = 2;round <= MAX_ROUNDS;round++)//loop over the rounds (started from 2 because we already finished first round)
			{
				string newCompressed = baseName + ".r" + to_string(round) + ".com";
				string newCod = baseName + ".r" + to_string(round) + ".cod";

				cout << "\nStarting round " << round << endl;

				if (!CompressOneRound(previousFile, newCompressed, newCod))//if one round is not compressed
				{
					remove(newCompressed.c_str());//delete the unsuccessful compressed file
					remove(newCod.c_str());//delete its coding information file

					break;
				}

				long long previousSize = GetFileSize(previousFile);
				long long newSize = GetFileSize(newCompressed);

				if (previousSize < 0 || newSize < 0)
				{
					remove(newCompressed.c_str());
					remove(newCod.c_str());

					return false;
				}

				cout << "Previous file size: " << previousSize << endl;//printing previous file size
				cout << "New file size: " << newSize << endl;//printing new file size

				if (newSize >= previousSize)
				{
					cout << "File did not become smaller." << endl;
					cout << "Stopping compression." << endl;

					remove(newCompressed.c_str());
					remove(newCod.c_str());

					break;
				}

				successfulRounds++;//increase successful rounds by one
				previousFile = newCompressed;

				cout << "Round " << round
					<< " completed successfully!" << endl;
			}

			string metaFilename = baseName + ".meta";
			ofstream metaFile(metaFilename);

			if (!metaFile.is_open())//if file is not openned
			{
				return false;
			}

			metaFile << inputFilename << endl;//writes the original filename into the metadata file.
			metaFile << successfulRounds << endl;//writes the number of successful compression rounds into the metadata file.

			metaFile.close();//close file

			cout << "\nRecursive Compression Completed!" << endl;
			cout << "successful rounds: " << successfulRounds << endl;

			return true;
		}
	};

	//2. Decompression
	class RecursiveDecompressor
	{
	public:
		bool DecompressFile(string baseName)
		{
			cout << "\nStarting recursive decompression" << endl;

			string metaFilename = baseName + ".meta";
			ifstream metaFile(metaFilename); //read metaFile
			//Check the meta file is opening and have no errors
			if (!metaFile.is_open())
			{
				cout << "Error opening metadata file!" << endl;
				return false;
			}

			string originalFilename;
			getline(metaFile, originalFilename); //Read the line in the original FileName
			
			int successfullRounds;

			if (!(metaFile >> successfullRounds) || successfullRounds < 1 || successfullRounds >5 || originalFilename == "")
			{
				metaFile.close();

				cout << "Invalid metadata file!" << endl;
				return false;
			}

			metaFile.close();

			string currentFile = baseName + ".r" + to_string(successfullRounds) + ".com"; // .com -> sucsessful rounds

			for (int round = successfullRounds; round >= 1; round--)
			{
				cout << "\nDecompressing round" << round << endl;

				string codFilename = baseName + ".r" + to_string(round) + ".cod"; // .cod-> rounds

				string outputFilename;

				if (round == 1) //Check that we have finished all the decompressed rounds 
				{
					outputFilename = originalFilename; //Save the original File in an output File
				}
				
				else
				{
					outputFilename = baseName + "temp" + to_string(round - 1); //still there is files to be decompressed
				}
					
				FileDecompressor decompressor; //Main decompressor function we take an object from the main Decompressor function

				//Check that the decompressor function is working and have no errors	
				if (!decompressor.LoadCodingInformation(codFilename))
					{
						cout << "Error loading coding information!" << endl;
						return false;
					}
					
				if (!decompressor.DecompressedFile(currentFile, outputFilename))
					{
						cout << "Error decompressing round!" << round << endl;
						return false;
					}
					
					
				currentFile = outputFilename; //Save the output File is to be the current file so we can use it to decompress again

					
				cout << "Round" << round << "decompressed successfully!"<< endl;

			}

			cout << "\nRecursive decompression completed!" << endl;
			cout << "Original file restored :" << originalFilename << endl; //after the decompression we have restored successfully the original file

			return true;
		}
	};

	//main function
	int main(int argc, char* argv[])//argv store values, argc store number of values entered
	{
		if (argc != 3)//if values entered less that 3 values
		{
			cout << "Invalid arguments!" << endl;
			cout << "Use: Application.exe -c filename" << endl;
			cout << "Or: Application.exe -d filename" << endl;
			cout << "Or: Application.exe -rc filename" << endl;
			cout << "Or: Application.exe -rd filename" << endl;
			return 1;//stop the program
		}

		string operation = argv[1];//operation -> -c,-d,-rc,-rd
		string filename = argv[2];// for ex: test.txt

		if (operation == "-c")
		{
			FrequencyTable table;//creating object called table by calling this class 
			table.ReadFile(filename);//reading table content

			HuffmanTree tree;//creating object called tree by calling this class
			tree.BuildTree(table);//building huffman tree

			HuffmanCodes codes;//creating object called codes by calling this class
			codes.GenerateCodes(tree.GetRoot());//Generating huffman codes

			FileCompressor compressor(codes);////creating object called compressor by calling this class
			
			if (!compressor.CompressFile(filename, filename + ".com", filename + ".cod", table.GetTotalBytes()))
			{
				cout << "Compression failed!" << endl;
				return 1;//stop the program
			}
			cout << "Compressed Successfully!" << endl;
		}

		else if (operation == "-d")
		{
			FileDecompressor decompressor; //creating object called decompressor by calling this class

			if (!decompressor.LoadCodingInformation(filename + ".cod"))
			{
				cout << "Could not load coding information!" << endl;
				return 1;
			}

			if (!decompressor.DecompressedFile(filename + ".com", filename))
			{
				cout << "Decompression failed" << endl;
				return 1;
			}

			cout << "Decompression successfull!" << endl;
		}

		else if (operation == "-rc")
		{
			RecursiveCompressor compressor; //creating object called compressor by calling this class
			if (!compressor.CompressFile(filename, filename))
			{
				cout << "Recursive compression failed!" << endl;
				return 1;
			}

			cout << "Recursive compression successful!" << endl;
		}
		else if (operation == "-rd")
		{
			RecursiveDecompressor decompressor;

			if (!decompressor.DecompressFile(filename))
			{
				cout << "Recursive decompression failed!" << endl;
				return 1;//stop the program
			}
			cout << "Recursive decompression successful!" << endl;
		}
		
		else
		{
			cout << "Unknown operation!" << endl;
			return 1;
		}

		return 0; //The code runs successfully
	}
