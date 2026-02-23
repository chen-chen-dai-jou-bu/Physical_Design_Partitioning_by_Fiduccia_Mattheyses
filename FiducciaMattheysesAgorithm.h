#ifndef FIDUCCIA_MATTHEYSES_ALGORITHM
#define FIDUCCIA_MATTHEYSES_ALGORITHM

#include <iostream>
#include <iomanip>
#include <fstream>
#include <string>
#include <sstream>
#include <unordered_map>
#include <set>
#include <tuple>
#include <time.h>
#include <cmath>
#include <climits>
#include <limits>
#include <future>
#include <thread>

#include "SettingParameters.h"
#include "Header.h"
#include "Partitioning.h"
#include "ParseFile.h"

class FiducciaMattheysesAlgorithm {
	public:

		/*
		 * Allocate a cell randomly to the partitioning 「From」、「To」
         * This function is used by caller initializePartitioning
         */
		static Cell* allocateCellByRandomly(Partitioning* partitioning, std::string cellTech, std::string cellNum) {

			std::srand(time(0));
			bool random = std::rand() % 2;
			const bool isBelongToPartitionFrom = 1, isBelongToPartitionTo = 0;

			Cell* cell;
			// Multi Cell Libraries
			if (partitioning->hasDifferentTechBetweenDice()) {
				Library* libraryDieA = partitioning->getLibraryDieA();
				Library* libraryDieB = partitioning->getLibraryDieB();

				Cell* cellOfDieA = libraryDieA->getCell(cellTech);
				Cell* cellOfDieB = libraryDieB->getCell(cellTech);
				if (cellOfDieA == NULL || cellOfDieB == NULL) {
					std::cout << "cell num = " << cellNum << std::endl;
					throw std::runtime_error("Error: Can't find a cell from cell library. (randomly) 57");
				}

				// Try to put DieA at first
				if (random) {
					if (partitioning->isAllowedToBeAddPartitionFrom(cellOfDieA)) {
						// copy a cell object and add to partitioning
						cell = new Cell(cellOfDieA->getCellName(), cellOfDieA->getArea(), cellNum, isBelongToPartitionFrom);
						partitioning->addCellToPartitioningFrom(cell);
					}
					else if (partitioning->isAllowedToBeAddPartitionTo(cellOfDieB)) {
						// copy a cell object and add to partitioning
						cell = new Cell(cellOfDieB->getCellName(), cellOfDieB->getArea(), cellNum, isBelongToPartitionTo);
						partitioning->addCellToPartitioningTo(cell);
					}
					else {
						throw std::runtime_error("Input File is not legal - The Cell " + cellNum + " can't be add to DieA or DieB. (by randomly)");
					}
				}
				// Try to put DieB at first
				else {
					if (partitioning->isAllowedToBeAddPartitionTo(cellOfDieB)) {
						cell = new Cell(cellOfDieB->getCellName(), cellOfDieB->getArea(), cellNum, isBelongToPartitionTo);
						partitioning->addCellToPartitioningTo(cell);
					}
					else if (partitioning->isAllowedToBeAddPartitionFrom(cellOfDieA)) {
						cell = new Cell(cellOfDieA->getCellName(), cellOfDieA->getArea(), cellNum, isBelongToPartitionFrom);
						partitioning->addCellToPartitioningFrom(cell);
					}
					else {
						throw std::runtime_error("The Cell " + cellNum + " can't be add to DieA or DieB. (by randomly)");
					}
				}
			}
			// Single Cell Library
			else {
				cell = partitioning->getCellFromLibraryDieA(cellTech);
				if (cell == NULL) {
					throw std::runtime_error("Error: Can't find a cell from cell library. (by randomly) 95");
				}
				// Try to put DieA at first
				if (random) {
					if (partitioning->isAllowedToBeAddPartitionFrom(cell)) {
						// copy a cell object and add to partitioning
						cell = new Cell(cell->getCellName(), cell->getArea(), cellNum, isBelongToPartitionFrom);
						partitioning->addCellToPartitioningFrom(cell);
					}
					else if (partitioning->isAllowedToBeAddPartitionTo(cell)) {
						// copy a cell object and add to partitioning
						cell = new Cell(cell->getCellName(), cell->getArea(), cellNum, isBelongToPartitionTo);
						partitioning->addCellToPartitioningTo(cell);
					}
					else {
						throw std::runtime_error("The Cell " + cellNum + " can't be add to DieA or DieB. (by randomly) 110");
					}
				}
				// Try to put DieB at first
				else {
					if (partitioning->isAllowedToBeAddPartitionTo(cell)) {
						cell = new Cell(cell->getCellName(), cell->getArea(), cellNum, isBelongToPartitionTo);
						partitioning->addCellToPartitioningTo(cell);
					}
					else if (partitioning->isAllowedToBeAddPartitionFrom(cell)) {
						cell = new Cell(cell->getCellName(), cell->getArea(), cellNum, isBelongToPartitionFrom);
						partitioning->addCellToPartitioningFrom(cell);
					}
					else {
						throw std::runtime_error("The Cell " + cellNum + " can't be add to DieA or DieB. (by randomly) 124");
					}
				}
			}

			return cell;
		}

		/*
		 * Allocate a cell by 「area」 the partitioning 「From」、「To」
		 * This function is used by caller initializePartitioning
		 */
		static Cell* allocateCellByArea(Partitioning* partitioning, std::string cellTech, std::string cellNum) {

			const bool isBelongToPartitionFrom = 1, isBelongToPartitionTo = 0;
			Cell* cell;
			// Multi Cell Libraries
			if (partitioning->hasDifferentTechBetweenDice()) {
				Library* libraryDieA = partitioning->getLibraryDieA();
				Library* libraryDieB = partitioning->getLibraryDieB();

				std::string cellName = ParseFile::trim(cellTech);
				Cell* cellOfDieA = libraryDieA->getCell(cellName);
				Cell* cellOfDieB = libraryDieB->getCell(cellName);
				if (cellOfDieA == NULL || cellOfDieB == NULL) {
					throw std::runtime_error("Error: Can't find a cell from cell library. (by according minimum area) 150");
				}

				unsigned long long cellAreaInDieA = cellOfDieA->getArea();
				unsigned long long cellAreaInDieB = cellOfDieB->getArea();

				// The case areaDieA > areaDieB
				if (cellAreaInDieA > cellAreaInDieB) {
					if (partitioning->isAllowedToBeAddPartitionTo(cellOfDieB)) {
						// copy a cell object and add to partitioning
						cell = new Cell(cellOfDieB->getCellName(), cellOfDieB->getArea(), cellNum, isBelongToPartitionTo);
						partitioning->addCellToPartitioningTo(cell);
					}
					else if (partitioning->isAllowedToBeAddPartitionFrom(cellOfDieA)) {
						// copy a cell object and add to partitioning
						cell = new Cell(cellOfDieA->getCellName(), cellOfDieA->getArea(), cellNum, isBelongToPartitionFrom);
						partitioning->addCellToPartitioningFrom(cell);
					}
					else {
						throw std::runtime_error("The Cell " + cellNum + " can't be add to DieA or DieB. (by according minimum area)");
					}
				}
				// The case areaDieA <= areaDieB
				else {
					if (partitioning->isAllowedToBeAddPartitionFrom(cellOfDieA)) {
						cell = new Cell(cellOfDieA->getCellName(), cellOfDieA->getArea(), cellNum, isBelongToPartitionFrom);
						partitioning->addCellToPartitioningFrom(cell);
					}
					else if (partitioning->isAllowedToBeAddPartitionTo(cellOfDieB)) {
						cell = new Cell(cellOfDieB->getCellName(), cellOfDieB->getArea(), cellNum, isBelongToPartitionTo);
						partitioning->addCellToPartitioningTo(cell);
					}
					else {
						throw std::runtime_error("The Cell " + cellNum + " can't be add to DieA or DieB. (by according minimum area)");
					}
				}
			}
			// Single Cell Library
			else {
				cell = partitioning->getCellFromLibraryDieA(cellTech);
				if (cell == NULL) {
					throw std::runtime_error("Error: Can't find a cell " + cellTech + " from cell library.");
				}
				if (partitioning->isAllowedToBeAddPartitionFrom(cell)) {
					cell = new Cell(cell->getCellName(), cell->getArea(), cellNum, isBelongToPartitionFrom);
					partitioning->addCellToPartitioningFrom(cell);
				}
				else if (partitioning->isAllowedToBeAddPartitionTo(cell)) {
					cell = new Cell(cell->getCellName(), cell->getArea(), cellNum, isBelongToPartitionTo);
					partitioning->addCellToPartitioningTo(cell);
				}
				else {
					throw std::runtime_error("The Cell " + cellNum + " can't be add to DieA or DieB. (by according minimum area)");
				}
			}

			return cell;
		}

		/*
		 * Initialize the partitioning 「From」、「To」
		 * we will assign cell to certain partitioning based by area size
		 */
		static void initializePartitioning(Partitioning* partitioning, std::fstream& file, int numberOfLines) {

			// Initialize Cell Libraries
			if (partitioning->getLibraries().size() == 0) {
				throw std::runtime_error("File doesn't have any cell library.");
			}
			else {
				if (ENABLE_THRESHOLD_COEFFICIENT) {
					partitioning->setMaximumThresholdInInGainTable(THRESHOLD_COEFFICIENT);
				}
				else {
					partitioning->setMaximumThresholdInInGainTable(LONG_MAX);
				}
				partitioning->allocateLibraryOfDieA();
				partitioning->allocateLibraryOfDieB();
				partitioning->setHasDifferentTechBetweenDice(partitioning->getTechOfDieA() != partitioning->getTechOfDieB());
			}

			// Partition 「From」, 「To」;
			// std::unordered_map<std::string, Cell*> partitioningFrom = {}, partitioningTo = {};
			std::unordered_map<std::string, Cell*> allCells = {};
			std::unordered_map<std::string, Cell*> backupCells = {};

			// Setup maximum area of Partition 「From」, 「To」
			unsigned long long maxAreaOfPartitionFrom = partitioning->getMaximumDieSize() * partitioning->getMaximumUtilizationOfPartitionFrom();
			partitioning->setMaximumAreaOfPartitionFrom(maxAreaOfPartitionFrom);
			unsigned long long maxAreaOfPartitionTo = partitioning->getMaximumDieSize() * partitioning->getMaximumUtilizationOfPartitionTo();
			partitioning->setMaximumAreaOfPartitionTo(maxAreaOfPartitionTo);

			// Line Example : 「Cell C1680 MC214」
			const int INDEX_CELL_NUM = 1;
			const int INDEX_CELL_TECH = 2;

			std::string line;
			int index = 0;
			while (index < numberOfLines) {

				// Read data from the file object and put it into a string.
				getline(file, line);

				// declaring vector to store the string after split
				std::vector<std::string> vector = ParseFile::splitString(line, ' ');;

				std::string cellNum = vector.at(INDEX_CELL_NUM);
				std::string cellTech = vector.at(INDEX_CELL_TECH);

				// Assign to partitioning 「From」 or 「To」 by cell area
				Cell* cell;
				if (INITAL_PARTITIONING_STYLE) {
					cell = allocateCellByArea(partitioning, cellTech, cellNum);
				}
				else {
					cell = allocateCellByRandomly(partitioning, cellTech, cellNum);
				}
				auto retPair = allCells.insert(make_pair(cell->getCellNumber(), cell));
				if (retPair.second != true) {
					throw std::runtime_error("Inserting a cell to all cells map fail.");
				}
				index++;
			}

			partitioning->setAllCells(allCells);
		}

		/*
		 * Initialize the net information.
		 * A net example is like below.
		 * ----------
		 * Net N1 4
		 * Cell C2197
		 * Cell C2201
		 * Cell C2542
		 * Cell C2605
		 * ----------
		 */
		static void initializeNets(Partitioning* partitioning, std::fstream& file, int numberOfNets) {

			clock_t start, end;
			start = clock();

			std::unordered_map<std::string, Cell*> allCells = partitioning->getAllCells();
			std::unordered_map<std::string, Net*> partitioningNets;

			// Line Example : 「Net N1 4」
			const int INDEX_NET_NUM = 1;
			const int INDEX_NET_WITH_CELLS_SIZE = 2;
			// Line Example : 「Cell C1680」
			const int INDEX_CELL_NUM = 1;

			std::string line;
			int index = 0, cutSize = 0;

			while (index < numberOfNets) {

				// Read data from the file object and put it into a string.
				getline(file, line);

				// declaring vector to store the string after split
				std::vector<std::string> vector = ParseFile::splitString(line, ' ');

				const std::string netNum = vector.at(INDEX_NET_NUM);
				const int netWithCellsSize = stoi(vector.at(INDEX_NET_WITH_CELLS_SIZE));

				Net* net = new Net(netNum, netWithCellsSize);
				// Store the cells which connect to this net
				std::unordered_map<std::string, Cell*> cellPointers = {};
				// The number of cells which are in partitioning 「From」 or partitioning 「To」
				int numberOfCellsInPartitioningFrom = 0, numberOfCellsInPartitioningTo = 0;

				for (int i = 0; i < netWithCellsSize; i++) {

					// Read data from the file object and put it into a string.
					getline(file, line);

					std::vector<std::string> vector = ParseFile::splitString(line, ' ');;

					const std::string cellNum = vector.at(INDEX_CELL_NUM);

					Cell* cell = allCells[cellNum];
					auto retPair = cellPointers.insert(make_pair(cell->getCellNumber(), cell));
					if (retPair.second == false) {
						throw std::runtime_error("Add cell to net fail.");
					}
					if (cell->isBelongToPartitionFrom()) {
						++numberOfCellsInPartitioningFrom;
					}
					else {
						++numberOfCellsInPartitioningTo;
					}
					// Add a net to each cell
					cell->addNetToCell(net);

				} // end of for-loop

				// Add cells to net
				net->setCellPointers(cellPointers);
				net->setNumberOfCellsInPartitioningFrom(numberOfCellsInPartitioningFrom);
				net->setNumberOfCellsInPartitioningTo(numberOfCellsInPartitioningTo);

				// Add net to the partitioning
				auto retPair = partitioningNets.insert(std::make_pair(netNum, net));
				if (retPair.second == false) {
					throw std::runtime_error("Inserting a cell to the net fail.");
				}

				// counting initial cut size
				if (net->getNumberOfCellsInPartitioningFrom() > 0 && net->getNumberOfCellsInPartitioningTo() > 0) {
					cutSize++;
				}
				index++;
			} // end of nets for-loop

			partitioning->setCutSize(cutSize);
			partitioning->setPartitioningNets(partitioningNets);

			end = clock();
			std::cout << "Initialize Nets Time = " << double(end - start) / CLOCKS_PER_SEC << std::endl;
		}

		// Compute each cell' cell gain
		static void initializeCellGain(Partitioning* partitioning) {

			std::unordered_map<std::string, Cell*> allCells = partitioning->getAllCells();
			std::map<long, std::unordered_map<std::string, Cell*>> cellGainTable = {};
			std::unordered_map<std::string, Cell*> backupCells = {};

			for (auto& i : allCells) {
				Cell* cell = i.second;

				// Iterating over the nets
				std::unordered_map<std::string, Net*> netPointers = cell->getNetPointers();
				for (auto& i : netPointers) {
					// Cell in Partition 「From」
					if (cell->isBelongToPartitionFrom()) {
						if (i.second->getNumberOfCellsInPartitioningFrom() == 1) {
							cell->incrementCellGain();
						}
						if (i.second->getNumberOfCellsInPartitioningTo() == 0) {
							cell->decrementCellGain();
						}
					}
					// Cell in Partition 「To」
					else {
						if (i.second->getNumberOfCellsInPartitioningTo() == 1) {
							cell->incrementCellGain();
						}
						if (i.second->getNumberOfCellsInPartitioningFrom() == 0) {
							cell->decrementCellGain();
						}
					}
				} // end of nets for-loop

				// Insert cell to cell gain table
				if (partitioning->isExceedAverageArea(cell) || ENABLE_USE_CELL_GAIN_BACKUPS) {
					backupCells[cell->getCellNumber()] = cell;
				}
				else {
					auto retPair = cellGainTable[cell->getCellGain()].insert(make_pair(cell->getCellNumber(), cell));
					if (retPair.second != true) {
						throw std::runtime_error("Inserting a cell to the cell gain table fail.");
					}
				}
			} // end of cells for-loop

			partitioning->setBackupCells(backupCells);
			partitioning->setCellGainTable(cellGainTable);
		}

		// select base cell, it has to conform following rules
		// 1. maximum cell gain
		// 2. cell is unLocked
		// 3. the target partitioning area will not exceed the area after moving
		static Cell* selectBaseCell(Partitioning* partitioning) {

			// Find the unlocked cell with maximum cell gain
			return partitioning->getBaseCell();
		}

		/*
		 * Cell Gain Update, the below is pseudo code.
		 *
		 * If T(n) = 0
		 *     If F(n) = 1
		 *         – gain(c)++; // for c ∈ n
		 *         – gain(c)--; // for c ∈ n
		 *         // do nothing
		 *      Else if F(n) = 2
		 *         – gain(c)++; // for c ∈ n
		 *         – gain(c)++; // for c ∈ n & F
		 *      Else
		 *         – gain(c)++; // for c ∈ n
		 * Else if T(n) = 1
		 *     If F(n) = 1
		 *         – gain(c)--; // for c ∈ n & T
		 *         – gain(c)--; // for c ∈ n
		 *     Else if F(n) = 2
		 *         – gain(c)--; // for c ∈ n & T
		 *         – gain(c)++; // for c ∈ n & F
		 *     Else
		 *         – gain(c)--; // for c ∈ n & T
		 * Else
		 *     If F(n) = 1
		 *         – gain(c)--; // for c ∈ n
		 *     Else if F(n) = 2
		 *         – gain(c)++; // for c ∈ n & F
		 * F(n)--;
		 * T(n)++;
		 */
		static void gainUpdatePartitioningFrom(Partitioning* partitioning, Net* net) {

			// If T(n) = 0
			if (net->getNumberOfCellsInPartitioningTo() == 0) {
				// If F(n) = 1
				if (net->getNumberOfCellsInPartitioningFrom() == 1) {
					// Nothing to do
				}
				// Else if F(n) = 2
				else if (net->getNumberOfCellsInPartitioningFrom() == 2) {
					for (auto& i : net->getCellPointers()) {
						Cell* cell = i.second;
						if (!cell->isLocked()) {

							partitioning->deleteCellGainTable(cell);
							// gain(c)++; // for c ∈ n
							cell->incrementCellGain();

							// gain(c)++; // for c ∈ n & F
							if (cell->isBelongToPartitionFrom()) {
								cell->incrementCellGain();
							}
							partitioning->addCellGainTable(cell);
						}
					} // end of for-loop
				}
				else {
					for (auto& i : net->getCellPointers()) {
						Cell* cell = i.second;
						if (!cell->isLocked()) {

							partitioning->deleteCellGainTable(cell);
							// gain(c)++; // for c ∈ n
							cell->incrementCellGain();
							partitioning->addCellGainTable(cell);
						}
					} // end of for-loop
				}
			}
			// Else if T(n) = 1
			else if (net->getNumberOfCellsInPartitioningTo() == 1) {
				// If F(n) = 1
				if (net->getNumberOfCellsInPartitioningFrom() == 1) {
					for (auto& i : net->getCellPointers()) {
						Cell* cell = i.second;
						if (!cell->isLocked()) {

							partitioning->deleteCellGainTable(cell);
							// gain(c)--; // for c ∈ n
							cell->decrementCellGain();
							// gain(c)--; // for c ∈ n & T
							if (!cell->isBelongToPartitionFrom()) {
								cell->decrementCellGain();
							}
							partitioning->addCellGainTable(cell);
						}
					} // end of for-loop
				}
				// Else if F(n) = 2
				else if (net->getNumberOfCellsInPartitioningFrom() == 2) {
					for (auto& i : net->getCellPointers()) {
						Cell* cell = i.second;
						if (!cell->isLocked()) {
							// gain(c)++; // for c ∈ n & F
							if (cell->isBelongToPartitionFrom()) {

								partitioning->deleteCellGainTable(cell);
								cell->incrementCellGain();
								partitioning->addCellGainTable(cell);
							}
							// gain(c)--; // for c ∈ n & T
							if (!cell->isBelongToPartitionFrom()) {

								partitioning->deleteCellGainTable(cell);
								cell->decrementCellGain();
								partitioning->addCellGainTable(cell);
							}
						}
					} // end of for-loop
				}
				else {
					for (auto& i : net->getCellPointers()) {
						Cell* cell = i.second;
						if (!cell->isLocked()) {
							// gain(c)--; // for c ∈ n & T
							if (!cell->isBelongToPartitionFrom()) {

								partitioning->deleteCellGainTable(cell);
								cell->decrementCellGain();
								partitioning->addCellGainTable(cell);
							}
						}
					} // end of for-loop
				}
			}
			else {
				// If F(n) = 1
				if (net->getNumberOfCellsInPartitioningFrom() == 1) {
					for (auto& i : net->getCellPointers()) {
						Cell* cell = i.second;
						if (!cell->isLocked()) {

							partitioning->deleteCellGainTable(cell);
							// gain(c)--; // for c ∈ n
							cell->decrementCellGain();
							partitioning->addCellGainTable(cell);
						}
					} // end of for-loop
				}
				else if (net->getNumberOfCellsInPartitioningFrom() == 2) {
					for (auto& i : net->getCellPointers()) {
						Cell* cell = i.second;
						if (!cell->isLocked()) {
							// gain(c)++; // for c ∈ n & F
							if (cell->isBelongToPartitionFrom()) {

								partitioning->deleteCellGainTable(cell);
								cell->incrementCellGain();
								partitioning->addCellGainTable(cell);
							}
						}
					} // end of for-loop
				}
			} // end of case T(n) != 0 and T(n) != 1
			// F(n)--;
			// T(n)++;
			net->decrementNumberOfCellsInPartitioningFrom();
			net->incrementNumberOfCellsInPartitioningTo();
		}

		/*
		 * Cell Gain Update, the below is pseudo code
		 * If F(n) = 0
		 *    If T(n) = 1
		 *      – gain(c)++; // for c ∈ n
		 *      – gain(c)--; // for c ∈ n
		 *    Else if T(n) = 2
		 *      – gain(c)++; // for c ∈ n
  		 *      – gain(c)++; // for c ∈ n & T
  		 *    Else
		 *      – gain(c)++; // for c ∈ n
		 * Else if F(n) = 1
		 *    If T(n) = 1
		 *       – gain(c)--; // for c ∈ n & F
		 *       – gain(c)--; // for c ∈ n
		 *     Else if T(n) = 2
  		 *       – gain(c)--; // for c ∈ n & F
  		 *       – gain(c)++; // for c ∈ n & T
  		 *     Else
  		 *       – gain(c)--; // for c ∈ n & F
		 * Else
  		 *     If T(n) = 1
  		 *       – gain(c)--; // for c ∈ n
  		 *     Else if T(n) = 2
  		 *       – gain(c)++; // for c ∈ n & T
		 *
		 * T(n)--;
		 * F(n)++;
		 */
		static void gainUpdatePartitioningTo(Partitioning* partitioning, Net* net) {

			// If F(n) = 0
			if (net->getNumberOfCellsInPartitioningFrom() == 0) {
				// If T(n) = 1
				if (net->getNumberOfCellsInPartitioningTo() == 1) {
					// Nothing to do
				}
				// Else if T(n) = 2
				else if (net->getNumberOfCellsInPartitioningTo() == 2) {
					for (auto& i : net->getCellPointers()) {
						Cell* cell = i.second;
						if (!cell->isLocked()) {

							partitioning->deleteCellGainTable(cell);
							// gain(c)++; // for c ∈ n
							cell->incrementCellGain();
							// gain(c)++; // for c ∈ n & T
							if (!cell->isBelongToPartitionFrom()) {
								cell->incrementCellGain();
							}
							partitioning->addCellGainTable(cell);
						}
					} // end of for-loop
				}
				else {
					for (auto& i : net->getCellPointers()) {
						Cell* cell = i.second;
						if (!cell->isLocked()) {

							partitioning->deleteCellGainTable(cell);
							// gain(c)++; // for c ∈ n
							cell->incrementCellGain();
							partitioning->addCellGainTable(cell);
						}
					} // end of for-loop
				}
			}
			// Else if F(n) = 1
			else if (net->getNumberOfCellsInPartitioningFrom() == 1) {
				// If T(n) = 1
				if (net->getNumberOfCellsInPartitioningTo() == 1) {
					for (auto& i : net->getCellPointers()) {
						Cell* cell = i.second;
						if (!cell->isLocked()) {

							partitioning->deleteCellGainTable(cell);
							// gain(c)--; // for c ∈ n
							cell->decrementCellGain();
							// gain(c)--; // for c ∈ n & F
							if (cell->isBelongToPartitionFrom()) {
								cell->decrementCellGain();
							}
							partitioning->addCellGainTable(cell);
						}
					} // end of for-loop
				}
				// Else if T(n) = 2
				else if (net->getNumberOfCellsInPartitioningTo() == 2) {
					for (auto& i : net->getCellPointers()) {
						Cell* cell = i.second;
						if (!cell->isLocked()) {
							// gain(c)--; // for c ∈ n & F
							if (cell->isBelongToPartitionFrom()) {

								partitioning->deleteCellGainTable(cell);
								cell->decrementCellGain();
								partitioning->addCellGainTable(cell);
							}
							// gain(c)++; // for c ∈ n & T
							if (!cell->isBelongToPartitionFrom()) {

								partitioning->deleteCellGainTable(cell);
								cell->incrementCellGain();
								partitioning->addCellGainTable(cell);
							}
						}
					} // end of for-loop
				}
				else {
					for (auto& i : net->getCellPointers()) {
						Cell* cell = i.second;
						if (!cell->isLocked()) {
							// gain(c)--; // for c ∈ n & F
							if (cell->isBelongToPartitionFrom()) {

								partitioning->deleteCellGainTable(cell);
								cell->decrementCellGain();
								partitioning->addCellGainTable(cell);
							}
						}
					} // end of for-loop
				}
			}
			else {
				// If T(n) = 1
				if (net->getNumberOfCellsInPartitioningTo() == 1) {
					for (auto& i : net->getCellPointers()) {
						Cell* cell = i.second;
						if (!cell->isLocked()) {

							partitioning->deleteCellGainTable(cell);
							// gain(c)--; // for c ∈ n
							cell->decrementCellGain();
							partitioning->addCellGainTable(cell);
						}
					} // end of for-loop
				}
				// Else if T(n) = 2
				else if (net->getNumberOfCellsInPartitioningTo() == 2) {
					for (auto& i : net->getCellPointers()) {
						Cell* cell = i.second;
						if (!cell->isLocked()) {
							// gain(c)++; // for c ∈ n & T
							if (!cell->isBelongToPartitionFrom()) {

								partitioning->deleteCellGainTable(cell);
								cell->incrementCellGain();
								partitioning->addCellGainTable(cell);
							}
						}
					} // end of for-loop
				}
			} // end of case F(n) != 0 and F(n) != 1
			// T(n)--;
			// F(n)++;
			net->decrementNumberOfCellsInPartitioningTo();
			net->incrementNumberOfCellsInPartitioningFrom();
		}

		static void gainUpdate(Partitioning* partitioning, Cell* baseCell) {

			// Remove from cell gain table
			partitioning->deleteCellGainTable(baseCell->getCellGain(), baseCell);

			// Original Partitioning
			// int orignialCellGain = baseCell->getCellGain();
			bool isBelongToPartitionFrom = baseCell->isBelongToPartitionFrom();

			// Lock base cell and complement its block
			partitioning->complementPartitioning(baseCell);
			baseCell->setIsBelongToPartitionFrom(!baseCell->isBelongToPartitionFrom());
			baseCell->setIsLocked(true);
			baseCell->setCellGain(INT_MIN);

			std::unordered_map<std::string, Net*> netPointers = baseCell->getNetPointers();

			/*-----------------------debug - count cut size--------------------------------*/
			/*
			int beforeCutSize = 0;
			for (auto&& i : partitioning.getPartitioningNets()) {
				if (i.second->getNumberOfCellsInPartitioningFrom() > 0 && i.second->getNumberOfCellsInPartitioningTo() > 0) {
					beforeCutSize++;
				}
			}
			*/
			/*-----------------------debug - count cut size--------------------------------*/

			for (auto& i : netPointers) {
				Net* net = i.second;

				// Cell is originally from Partition 「From」
				if (isBelongToPartitionFrom) {
					gainUpdatePartitioningFrom(partitioning, net);
				}
				// Cell in Partition 「To」
				else {
					gainUpdatePartitioningTo(partitioning, net);
				} // for else-case
			} // end for-loop

			/*-----------------------debug - count cut size--------------------------------*/
			/*
			int afterCutSize = 0;
			for (auto&& i : partitioning.getPartitioningNets()) {
				if (i.second->getNumberOfCellsInPartitioningFrom() > 0 && i.second->getNumberOfCellsInPartitioningTo() > 0) {
					afterCutSize++;
				}
			}
			if (abs(afterCutSize - beforeCutSize) != abs(orignialCellGain)) {
				cout << "afterCutSize = " << afterCutSize << ", beforeCutSize = " << beforeCutSize << ", cellGain = " << orignialCellGain << endl;
			}
			*/
			/*-----------------------debug - count cut size--------------------------------*/
		}

		static Partitioning* optimizePartitioning(Partitioning* partitioning) {

			// Copy a initial partitioning before executing the algorithm
			Partitioning* initialPartitioning = new Partitioning(partitioning);
			// Copy a partitioning which will be modified later
			Partitioning* modifiedPartitioning = new Partitioning(partitioning);

			// 1. Gain computation
			// std::cout << "initialize cell gain table..." << std::endl;
			FiducciaMattheysesAlgorithm::initializeCellGain(modifiedPartitioning);

			// The history to record the cells which are be moved
			std::vector<Cell*> movedHistory = {};

			// If the difference between partial sum and maximum partial sum too large, we will terminate optimization and return the result.
			const long maximumDifferencePartialSum = MAXIMUM_DIFFERENCE_PARTIAL_SUM_COEFFICIENT;
			
			long partialSum = LONG_MIN, maximumPartialSum = LONG_MIN;
			unsigned int partialSumIndex = 0, maximumPartialSumIndex = 0;

			// clock_t start, end;

			// Two conditions to break out of a loop
			// 1. There is no suitable base cell to be swapped
			// 2. ABS(Maximum Partial - Partial Sum) is too large. (MAXIMUM_DIFFERENCE_PARTIAL_SUM)
			while (true) {
				// 2. Select a base cell. can't find a base cell and exit.
				// start = clock();
				// std::cout << "select base cell..." << std::endl;
				Cell* baseCell = FiducciaMattheysesAlgorithm::selectBaseCell(modifiedPartitioning);
				if (baseCell == NULL) {
					break;
				}
				// end = clock();
				// double elapsed = double(end - start) / CLOCKS_PER_SEC;
				// std::cout << "Time taken by selectBaseCell is : " << elapsed << std::endl;

				// 3. Move and lock the base cell and update gain.
				long cellGain = baseCell->getCellGain();
				if (baseCell->getCellGain() == INT_MIN) {
					std::cout << "base cell : " << baseCell->getCellNumber() << std::endl;
				}
				// start = clock();
				// std::cout << "select gain update..." << std::endl;
				FiducciaMattheysesAlgorithm::gainUpdate(modifiedPartitioning, baseCell);
				// end = clock();
				// elapsed = double(end - start) / CLOCKS_PER_SEC;
				// std::cout << "Time taken by gainUpdate is : " << elapsed << std::endl;

				// Record the moved cell and maximum partial sum
				movedHistory.push_back(baseCell);
				if (partialSum == LONG_MIN) {
					partialSum = cellGain;
					partialSumIndex++;
				}
				else {
					partialSum += cellGain;
					partialSumIndex++;
					if (partialSum > maximumPartialSum) {
						maximumPartialSum = partialSum;
						maximumPartialSumIndex = partialSumIndex;
					}
					if (abs(maximumPartialSum - partialSum) > maximumDifferencePartialSum) {
						break;
					}
				}
				double runningTime = (clock() - RUNNING_START) / CLOCKS_PER_SEC;;
				if (runningTime > TIME_LIMIT) {
					COUNTINED_ITERATING_FM = false;
					break;
				}
			}
			modifiedPartitioning->setMaximumPartialSum(maximumPartialSum);
			// std::cout << "Fiduccia–Mattheyses algorithm done." << std::endl;
			// End Fiduccia–Mattheyses algorithm

			// If we can improve cut size through FM algorithm, recovery partitioning to the steps with maximumPartialSum
			if (maximumPartialSum > 0) {

				// Recovery the best situation (maximum partial sum) by using initial partitioning
				auto initialAllCells = initialPartitioning->getAllCells();
				for (unsigned i = 0; i < maximumPartialSumIndex; i++) {

					// Let initial cell sync to the final block the cell should be belonged
					Cell* movedCell = movedHistory[i];
					Cell* initialCell = initialAllCells[movedCell->getCellNumber()];

					std::unordered_map<std::string, Net*> netPointers = initialCell->getNetPointers();
					for (auto& i : netPointers) {
						Net* net = i.second;
						if (initialCell->isBelongToPartitionFrom()) {
							net->decrementNumberOfCellsInPartitioningFrom();
							net->incrementNumberOfCellsInPartitioningTo();
						}
						else {
							net->incrementNumberOfCellsInPartitioningFrom();
							net->decrementNumberOfCellsInPartitioningTo();
						}
					} // end of for-loop

					// unLock base cell and complement its block
					initialPartitioning->complementPartitioning(initialCell);
					initialCell->setIsBelongToPartitionFrom(!initialCell->isBelongToPartitionFrom());
					initialCell->setIsLocked(true);
				} // end of for-loop

				initialPartitioning->setCutSize(partitioning->getCutSize() - maximumPartialSum);
			}

			return initialPartitioning;
		}
};

#endif /* PARTIONING_H */