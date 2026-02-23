// Partitioning.cpp : 此檔案包含 'main' 函式。程式會於該處開始執行及結束執行。
#include <iostream>
#include <iomanip>
#include <fstream>
#include <string>
#include <filesystem>
#include <unordered_map>
#include <set>
#include <tuple>
#include <time.h>
#include <cmath>
#include <future>
#include <thread>

#include "FiducciaMattheysesAgorithm.h"
#include "Partitioning.h"
#include "CellLibrary.h"
#include "Header.h"
#include "ParseFile.h"

using namespace std;

// File Index
const string LINE_INDEX_NUM_TECH("NumTechs");
const string LINE_INDEX_CELL_LIBRARY("Tech");

const string LINE_INDEX_DIE_SIZE("DieSize");
const string LINE_INDEX_UTILIZATION_A("DieA");
const string LINE_INDEX_UTILIZATION_B("DieB");

const string LINE_INDEX_CELL_LIST("NumCells");
const string LINE_INDEX_NETS_LIST("NumNets");

string writeOutputFile(Partitioning&, string);
/*
 *  Define : Create a cell library from file line by line. 
             Return a map whose key is by cell name and value is a cell class instance.
 *
 *  file : File source stream.
 *  numberOfLines : The size of cell library. Reading the file is limited by this argument.
 */
Library* getCellLibrary(fstream &file, string libraryName, int numberOfLines) {
    
    unordered_map<string, Cell*> cells = {};
    string line;

    // Line Example : 「LibCell MC1 69 176」
    const int INDEX_NAME   = 1;
    const int INDEX_HEIGHT = 2;
    const int INDEX_WIDTH  = 3;
    
    int index = 0;
    unsigned long long totalArea = 0;
    while(index < numberOfLines) {

        // Read data from the file object and put it into a string.
        getline(file, line);

        // declaring vector to store the string after split
        vector<string> vector = ParseFile::splitString(line, ' ');;

        string name = string(vector.at(INDEX_NAME));
        unsigned long long height = std::stoull(vector.at(INDEX_HEIGHT));
        unsigned long long width = std::stoull(vector.at(INDEX_WIDTH));
        
		// We don't use a double to represent a utilization like 0.8.
		// Otherwise, we use integers to represent utilization.So, we have to multiply the area of the die by 100 when calculating.
        // area of the die A x 100 <= maximum die size x utilization A
        Cell* cell = new Cell(name, height * width * 100);
        
        auto retPair = cells.insert(std::make_pair(name, cell));
        if (retPair.second != true) {
            throw std::runtime_error("Inserting a cell to the library fail.");
        }

        totalArea += cell->getArea();
        index++;
    }
    
    return new Library(libraryName, cells, totalArea / numberOfLines);
}

int main(int argc, char* argv[]) {

	try {
		// open a file to perform read operation using file object.
		/*
		string fileName;
		cout << "Type your file name from the test case folder (without extension name): ";
		cin >> fileName;

		cout << endl << "1. The fixed initial partitioning style is by allocating the cells with the minimum area which depend on its cell library." << endl;
		cout << "2. The random initial partitioning style could happen the cell can't to add to DieA/DieB. You may execute multiple times to get a satisfied partitioning." << endl;
		cout << "Type your initial partitioning style to put the cells between DieA/DieB (1 = allocate by area, 0 = randomly):";
		cin >> FiducciaMattheysesAlgorithm::INITAL_PARTITIONING_STYLE;
		*/
		vector<string> allArgs(argv, argv + argc);

		string inputFilePath = allArgs.at(1);
		cout << "input file path = " << inputFilePath << endl;

		string outputFilePath = allArgs.at(2);
		cout << "outputFilePath file path = " << outputFilePath << endl;

		bool INITAL_PARTITIONING_STYLE;
		if (allArgs.size() > 3) {
			std::istringstream(allArgs.at(3)) >> INITAL_PARTITIONING_STYLE;
		}

		fstream file;
		file.open(inputFilePath, ios::in);
		if (!file) {
			throw std::runtime_error("File is not exist.");
		}

		RUNNING_START = clock();
		Partitioning* partitioning = new Partitioning();

		// Checking whether the file is open.
		if (file.is_open()) {
			string line;
			// Read data from the file object and put it into a string.
			while (getline(file, line)) {

				// Example : 「NumTech 2」
				if (line.find(LINE_INDEX_NUM_TECH) != string::npos) {
					vector<string> info = ParseFile::splitString(line, ' ');
					int numLibrary = stoi(info.at(1));

					cout << "LINE_INDEX_NUM_TECH = " << line << endl;
					continue;
				}
				// Example : 「Tech TA 250」or「Tech TB 250」
				if (line.find(LINE_INDEX_CELL_LIBRARY) != string::npos) {
					vector<string> info = ParseFile::splitString(line, ' ');
					string libraryName = info.at(1);
					int librarySize = stoi(info.at(2));

					Library* library = getCellLibrary(file, libraryName, librarySize);
					partitioning->addLibraries(library);
					cout << "LINE_INDEX_CELL_LIBRARY = " << line << endl;
					continue;
				}
				// Example : 「DieSize 10175 8151」
				if (line.find(LINE_INDEX_DIE_SIZE) != string::npos) {
					vector<string> info = ParseFile::splitString(line, ' ');
					unsigned long long dieSize = std::stoull(info.at(1)) * std::stoull(info.at(2));

					partitioning->setMaximumDieSize(dieSize);
					cout << "LINE_INDEX_DIE_SIZE = " << line << endl;
					continue;
				}
				// Example : 「DieA TA 70」
				if (line.find(LINE_INDEX_UTILIZATION_A) != string::npos) {
					vector<string> info = ParseFile::splitString(line, ' ');
					string techOfDieA = info.at(1);
					unsigned long long utilization = std::stoull(info.at(2));

					partitioning->setMaximumUtilizationOfPartitionFrom(utilization);
					partitioning->setTechOfDieA(techOfDieA);
					cout << "LINE_INDEX_UTILIZATION_A = " << line << endl;
					continue;
				}
				// Example : 「DieB TB 75」
				if (line.find(LINE_INDEX_UTILIZATION_B) != string::npos) {
					vector<string> info = ParseFile::splitString(line, ' ');
					string techOfDieB = info.at(1);
					unsigned long long utilization = std::stoull(info.at(2));

					partitioning->setTechOfDieB(techOfDieB);
					partitioning->setMaximumUtilizationOfPartitionTo(utilization);
					cout << "LINE_INDEX_UTILIZATION_B = " << line << endl;
					continue;
				}
				// Example : 「NumCells 2735」
				if (line.find(LINE_INDEX_CELL_LIST) != string::npos) {
					vector<string> info = ParseFile::splitString(line, ' ');
					int sizeOfCells = stoi(info.at(1));

					cout << "LINE_INDEX_CELL_LIST = " << line << endl;
					FiducciaMattheysesAlgorithm::initializePartitioning(partitioning, file, sizeOfCells);
					continue;
				}

				// Example : 「NumNets 2644」
				if (line.find(LINE_INDEX_NETS_LIST) != string::npos) {
					vector<string> info = ParseFile::splitString(line, ' ');
					int sizeOfNets = stoi(info.at(1));

					cout << "LINE_INDEX_NETS_LIST = " << line << endl;
					FiducciaMattheysesAlgorithm::initializeNets(partitioning, file, sizeOfNets);
					continue;
				}
			}

			// Close the file object.
			file.close();
		}

		// Start Fiduccia–Mattheyses algorithm

		// We will iterate the algorithm multiple times until there is no further improvement.
		clock_t startLoop, endLoop;
		startLoop = clock();
		
		Partitioning* firstOptimizedPartition = FiducciaMattheysesAlgorithm::optimizePartitioning(partitioning);
		
		endLoop = clock();
		double loopTime = double(endLoop - startLoop) / CLOCKS_PER_SEC;
		cout << "Fiduccia-Mattheyses Algorithm 1 Time = " << loopTime << endl;

		// This value COUNTINED_ITERATING_F will be modified in FiducciaMattheysesAlgorithm::optimizePartitioning
		if (COUNTINED_ITERATING_FM) {
			int index = 2;
			do {
				startLoop = clock();
				Partitioning* secondOptimizedPartition = FiducciaMattheysesAlgorithm::optimizePartitioning(firstOptimizedPartition);
				endLoop = clock();

				if (secondOptimizedPartition->getCutSize() == firstOptimizedPartition->getCutSize()) {
					break;
				}
				else {
					firstOptimizedPartition = secondOptimizedPartition;
				}

				loopTime = double(endLoop - startLoop) / CLOCKS_PER_SEC;
				cout << "Fiduccia-Mattheyses Algorithm " << index << " Time = " << loopTime << endl;

				index++;
			} while (COUNTINED_ITERATING_FM);
		}
		// End Fiduccia–Mattheyses algorithm

		outputFilePath = writeOutputFile(*firstOptimizedPartition, outputFilePath);

		cout << "Running Time = " << double(clock() - RUNNING_START) / CLOCKS_PER_SEC << endl;
		cout << "CutSize = " << firstOptimizedPartition->getCutSize() << endl;
		cout << "Final output file path = " << outputFilePath << endl;
	}
	catch (const exception& error) {
		cerr << error.what() << endl;
	}
}

// Check file if exist. if it exists, giving another name
inline string getOutputFileName(string outputFilePath) {

	filesystem::path relativePath(outputFilePath);
	string fileName = relativePath.stem().string();
	string extensionName = relativePath.extension().string();
	string newFileName = fileName;
	int index = 0;
	while (ifstream(outputFilePath)) {
		index++;
		newFileName = fileName;
		newFileName += "-";
		newFileName += to_string(index);
		newFileName += extensionName;
		outputFilePath = relativePath.remove_filename().string() + newFileName;
	}
	return outputFilePath;
}

string writeOutputFile(Partitioning& partitioning, string outputFilePath) {

	string newOutputPath = getOutputFileName(outputFilePath);
	ofstream outfile(newOutputPath);
    
	if (!outfile.is_open()) {
		cerr << "Couldn't open output file" << endl;
	}

	// CutSize N
	outfile << "CutSize " << partitioning.getCutSize() << endl;
    // DieA N
    outfile << "DieA " << partitioning.getPartitioningFrom().size() << endl;
    // Cells List in DieA
	for (auto&& i : partitioning.getPartitioningFrom()) {
		outfile << i.first << endl;
	}
	// DieB N
	outfile << "DieB " << partitioning.getPartitioningTo().size() << endl;
	for (auto&& i : partitioning.getPartitioningTo()) {
		outfile << i.first << endl;
	}
	outfile.close();
	return newOutputPath;
}

// 執行程式: Ctrl + F5 或 [偵錯] > [啟動但不偵錯] 功能表
// 偵錯程式: F5 或 [偵錯] > [啟動偵錯] 功能表

// 開始使用的提示: 
//   1. 使用 [方案總管] 視窗，新增/管理檔案
//   2. 使用 [Team Explorer] 視窗，連線到原始檔控制
//   3. 使用 [輸出] 視窗，參閱組建輸出與其他訊息
//   4. 使用 [錯誤清單] 視窗，檢視錯誤
//   5. 前往 [專案] > [新增項目]，建立新的程式碼檔案，或是前往 [專案] > [新增現有項目]，將現有程式碼檔案新增至專案
//   6. 之後要再次開啟此專案時，請前往 [檔案] > [開啟] > [專案]，然後選取 .sln 檔案
