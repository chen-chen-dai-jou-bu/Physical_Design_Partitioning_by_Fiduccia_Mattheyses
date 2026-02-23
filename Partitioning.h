
#ifndef PARTIONING_H
#define PARTIONING_H

#include <string>
#include <vector>
#include <map>
#include <unordered_map>

#include "Header.h"
#include "CellLibrary.h"

class Partitioning {
	private : 
		// Cell Library, Library From will be used in partitioning ¡uFrom¡v
		// Library To will be used in partitioning ¡uTo¡v
		std::unordered_map<std::string, Library*> _libraries;
		Library* _libraryDieA = NULL;
		Library* _libraryDieB = NULL;

		// Does dice have different Tech Cell Libraries
		// Ex. DieA TA 70
		//     DieB TB 75 -> _hasDifferentTechBetweenDice is false
		// Ex. DieA TA 70
		//     DieB TA 75 -> _hasDifferentTechBetweenDice is true
		bool _hasDifferentTechBetweenDice = false;

		// initial value by file
		std::string _techOfDieA;
		std::string _techOfDieB;

		// Cells with too large area. we will not add them to cell gain table at first.
		// Only when cell table is empty, we choose to add them to it.
		std::unordered_map<std::string, Cell*> _backupCells;
		
		// initial value by file
		unsigned long long _maximumDieSize = 0;

		// maximum partial sum
		unsigned long long _maximumPartialSum = 0;
		// initial cut size
		unsigned long long _cutSize = 0;

		// initial value by file
		// we don't use a double to represent a utilization like 0.8.
		// otherwise, we use integers to represent utilization. So, we have to multiply the area of the die by 100 when calculating.
		// area of the die A x 100 <= maximum die size x utilization A
		unsigned long long _maximumUtilizationOfPartitionFrom = 0;
		unsigned long long _maximumUtilizationOfPartitionTo = 0;

		// Maximum area of partition = maximum DieSize x maximum Utilization of partition
		unsigned long long _maximumAreaOfPartitionFrom = 0;
		unsigned long long _maximumAreaOfPartitionTo = 0;

		// This value will be used in cell gain table
		// initial value = number of cells / THRESHOLD_COEFFICIENT (Partitioning.cpp)
		unsigned long long _maximumThresholdInInGainTable = 0;

		unsigned long long _areaOfPartitionFrom = 0;
		unsigned long long _areaOfPartitionTo = 0;

		// Cell Gain Table
		std::map<long, std::unordered_map<std::string, Cell*>> _cellGainTable;

		// Store all cells' pointers
		std::unordered_map<std::string, Cell*> _allCells;

		// The partitioning ¡uFrom¡v
		std::unordered_map<std::string,Cell*> _partitioningFrom;

		// The partitioning ¡uTo¡v
		std::unordered_map<std::string,Cell*> _partitioningTo;

		// Store all nets' pointers
		std::unordered_map<std::string,Net*> _partitioningNets;
    public :

		Partitioning() {

		}

		Partitioning(Partitioning* partitioning) {

			this->_cutSize = partitioning->getCutSize();
			std::unordered_map<std::string, Cell*> allCells = {};
			std::unordered_map<std::string, Cell*> partitioningFrom = {};
			std::unordered_map<std::string, Cell*> partitioningTo = {};
			std::unordered_map<std::string, Net*> partitioningNets;

			// Copy partitioning ¡uFrom¡v
			for (auto&& i : partitioning->getPartitioningFrom()) {
				Cell* cell = new Cell(i.second->getCellName(), i.second->getArea(), i.second->getCellNumber(), i.second->isBelongToPartitionFrom());
				auto retPair = partitioningFrom.insert(make_pair(i.second->getCellNumber(), cell));
				if (retPair.second != true) {
					throw std::runtime_error("Constructor a partitioning by partitioning fail.  Inserting partitioning ¡uFrom¡v fail.");
				}
				retPair = allCells.insert(make_pair(i.second->getCellNumber(), cell));
				if (retPair.second != true) {
					throw std::runtime_error("Constructor a partitioning by partitioning fail.  Inserting All Cells map from ¡uFrom¡v fail.");
				}
			}
			// Copy partitioning ¡uTo¡v
			for (auto&& i : partitioning->getPartitioningTo()) {
				Cell* cell = new Cell(i.second->getCellName(), i.second->getArea(), i.second->getCellNumber(), i.second->isBelongToPartitionFrom());
				auto retPair = partitioningTo.insert(make_pair(i.second->getCellNumber(), cell));
				if (retPair.second != true) {
					throw std::runtime_error("Constructor a partitioning by partitioning fail. Inserting partitioning ¡uTo¡v fail.");
				}
				retPair = allCells.insert(make_pair(i.second->getCellNumber(), cell));
				if (retPair.second != true) {
					throw std::runtime_error("Constructor a partitioning by partitioning fail.  Inserting All Cells map from ¡uTo¡v fail.");
				}
			}
			// Copy Nets Information
			for (auto&& i : partitioning->getPartitioningNets()) {

				Net* net = new Net(i.second->getNetNumber(), i.second->getNetWithCellsSize());
				net->setNumberOfCellsInPartitioningFrom(i.second->getNumberOfCellsInPartitioningFrom());
				net->setNumberOfCellsInPartitioningTo(i.second->getNumberOfCellsInPartitioningTo());

				// Store the cells which connect to this net
				std::unordered_map<std::string, Cell*> cellPointers = {};
				for (auto&& j : i.second->getCellPointers()) {

					Cell* cell = allCells[j.second->getCellNumber()];
					auto retPair = cellPointers.insert(make_pair(cell->getCellNumber(), cell));
					if (retPair.second == false) {
						throw std::runtime_error("Add cell to net fail.");
					}
				}

				// Add cells to net
				net->setCellPointers(cellPointers);
				net->setNumberOfCellsInPartitioningFrom(i.second->getNumberOfCellsInPartitioningFrom());
				net->setNumberOfCellsInPartitioningTo(i.second->getNumberOfCellsInPartitioningTo());

				// Add a net to each cell
				for (auto& it : cellPointers) {
					Cell* cell = it.second;
					cell->addNetToCell(net);
				}

				// Add net to the partitioning
				auto retPair = partitioningNets.insert(std::make_pair(i.second->getNetNumber(), net));
				if (retPair.second == false) {
					throw std::runtime_error("Inserting a cell to the net fail.");
				}
			}
			this->_hasDifferentTechBetweenDice = partitioning->hasDifferentTechBetweenDice();
			this->_maximumDieSize = partitioning->getMaximumDieSize();
			this->_maximumAreaOfPartitionFrom = partitioning->getMaximumAreaOfPartitionFrom();
			this->_maximumAreaOfPartitionTo = partitioning->getMaximumAreaOfPartitionTo();
			this->_areaOfPartitionFrom = partitioning->getAreaOfPartitionFrom();
			this->_areaOfPartitionTo = partitioning->getAreaOfPartitionTo();
			this->_libraries = partitioning->getLibraries();
			this->_libraryDieA = partitioning->getLibraryDieA();
			this->_libraryDieB = partitioning->getLibraryDieB();
			this->_techOfDieA = partitioning->getTechOfDieA();
			this->_techOfDieB = partitioning->getTechOfDieB();
			this->_allCells = allCells;
			this->_partitioningFrom = partitioningFrom;
			this->_partitioningTo = partitioningTo;
			this->_partitioningNets = partitioningNets;
		}

		//----------Start of Operations of Cell Library----------
		void setTechOfDieA(std::string techOfDieA) {
			this->_techOfDieA = techOfDieA;
		}
		std::string getTechOfDieA() {
			return this->_techOfDieA;
		}
		void setTechOfDieB(std::string techOfDieB) {
			this->_techOfDieB = techOfDieB;
		}
		std::string getTechOfDieB() {
			return this->_techOfDieB;
		}
		void setHasDifferentTechBetweenDice(bool hasDifferentTechBetweenDice) {
			this->_hasDifferentTechBetweenDice = hasDifferentTechBetweenDice;
		}
		bool hasDifferentTechBetweenDice() {
			return this->_hasDifferentTechBetweenDice;
		}
		void allocateLibraryOfDieA() {
			// Allocate cell libraries
			if (this->_libraries.size() == 0) {
				throw std::runtime_error("File doesn't have any cell library.");
			}
			else {
				int count = _libraries.count(_techOfDieA);
				if (count == 0) {
					throw std::runtime_error("DieA Tech = " + _techOfDieA + " doesn't exist.");
				}
				else {
					this->_libraryDieA = _libraries[_techOfDieA];
				}
			}
		}
		void allocateLibraryOfDieB() {
			// Allocate cell libraries
			if (this->_libraries.size() == 0) {
				throw std::runtime_error("File doesn't have any cell library.");
			}
			else {
				int count = _libraries.count(_techOfDieB);
				if (count == 0) {
					throw std::runtime_error("DieB Tech = " + _techOfDieB + " doesn't exist.");
				}
				else {
					this->_libraryDieB = _libraries[_techOfDieB];
				}
			}
		}
		void addLibraries(Library* library) {
			auto retPair = this->_libraries.insert(make_pair(library->getName(), library));
			if (retPair.second != true) {
				throw std::runtime_error("Inserting a library to libraries fail.");
			}
		}
		void setLibraries(std::unordered_map<std::string, Library*> libraries) {
			this->_libraries = libraries;
		}
		std::unordered_map<std::string, Library*> getLibraries() {
			return this->_libraries;
		}
		void setLibraryDieA(Library* library) {
			this->_libraryDieA = library;
		}
		Library* getLibraryDieA() {
			return this->_libraryDieA;
		}
		Cell* getCellFromLibraryDieA(std::string cellName) {
			return this->_libraryDieA->getCell(cellName);
		}
		void setLibraryDieB(Library* library) {
			this->_libraryDieB = library;
		}
		Library* getLibraryDieB() {
			return this->_libraryDieB;
		}
		Cell* getCellFromLibraryDieB(std::string cellName) {
			return this->_libraryDieB->getCell(cellName);
		}
		//----------End of Operations of Cell Library----------

		void setBackupCells(std::unordered_map<std::string, Cell*>& backupCells) {
			this->_backupCells = backupCells;
		}
		std::unordered_map<std::string, Cell*> getBackupCells() {
			return this->_backupCells;
		}
		bool isExistInBackupCells(std::string cellNumber) {
			return _backupCells.count(cellNumber);
		}
		void setCutSize(unsigned long long cutSize) {
			this->_cutSize = cutSize;
		}
		unsigned long long getCutSize() {
			return this->_cutSize;
		}
		void setMaximumPartialSum(unsigned long long maximumPartialSum) {
			this->_maximumPartialSum = maximumPartialSum;
		}
		unsigned long long getMaximumPartialSum() {
			return this->_maximumPartialSum;
		}
		void setMaximumDieSize(unsigned long long maximumDieSize) {
			this->_maximumDieSize = maximumDieSize;
		}
		unsigned long long getMaximumDieSize() {
			return this->_maximumDieSize;
		}
		void setMaximumUtilizationOfPartitionFrom(unsigned long long maximumUtilizationOfPartitionFrom) {
			this->_maximumUtilizationOfPartitionFrom = maximumUtilizationOfPartitionFrom;
		}
		unsigned long long getMaximumUtilizationOfPartitionFrom() {
			return this->_maximumUtilizationOfPartitionFrom;
		}
		void setMaximumAreaOfPartitionFrom(unsigned long long maximumAreaOfPartitionFrom) {
			this->_maximumAreaOfPartitionFrom = maximumAreaOfPartitionFrom;
		}
		unsigned long long getMaximumAreaOfPartitionFrom() {
			return _maximumAreaOfPartitionFrom;
		}
		void setMaximumUtilizationOfPartitionTo(unsigned long long maximumUtilizationOfPartitionTo) {
			this->_maximumUtilizationOfPartitionTo = maximumUtilizationOfPartitionTo;
		}
		unsigned long long getMaximumUtilizationOfPartitionTo() {
			return this->_maximumUtilizationOfPartitionTo;
		}
		void setMaximumAreaOfPartitionTo(unsigned long long maximumAreaOfPartitionTo) {
			this->_maximumAreaOfPartitionTo = maximumAreaOfPartitionTo;
		}
		unsigned long long getMaximumAreaOfPartitionTo() {
			return _maximumAreaOfPartitionTo;
		}
		unsigned long long getAreaOfPartitionFrom() {
			return this->_areaOfPartitionFrom;
		}
		unsigned long long getAreaOfPartitionTo() {
			return this->_areaOfPartitionTo;
		}

		//----------Start of The Operations of Cell Gain Table----------
		void setCellGainTable(std::map<long, std::unordered_map<std::string, Cell*>>& cellGainTable) {
			this->_cellGainTable = cellGainTable;
		}
		std::map<long, std::unordered_map<std::string, Cell*>> getCellGainTable() {
			return this->_cellGainTable;
		}
		void addCellGainTable(Cell* cell) {

			if (_backupCells.count(cell->getCellNumber()) == 0) {
				auto retPair = _cellGainTable[cell->getCellGain()].insert(make_pair(cell->getCellNumber(), cell));
				if (retPair.second != true) {
					throw std::runtime_error("Inserting a cell to the cell gain table fail.");
				}
			}
		}
		void deleteCellGainTable(Cell* cell) {

			if (this->_backupCells.count(cell->getCellNumber()) == 0) {
				int num = _cellGainTable[cell->getCellGain()].erase(cell->getCellNumber());
				if (num == 0) {
					/*------------------------debug------------------------*/
					/*
					std::cout << "cell number = " << cell->getCellNumber() << ", cell gain = " << cell->getCellGain() << std::endl;

					for (auto it = _cellGainTable.rbegin(); it != _cellGainTable.rend(); ++it) {
						std::cout << it->first << std::endl;
						for (auto&& i : it->second) {

							if (i.second->getCellNumber().compare(cell->getCellNumber()) == 0) {
								std::cout << "1 cell number = " << i.second->getCellNumber() << ", cell gain = " << i.second->getCellGain() << std::endl;
							}
						}
					} // end for-loop


					for (auto it = _cellGainTable.rbegin(); it != _cellGainTable.rend(); ++it) {
						std::cout << "index:" << it->first << ",count:" << it->second.count(cell->getCellNumber()) << std::endl;
					} // end for-loop
					int count = _cellGainTable[cell->getCellGain()].count(cell->getCellNumber());
					*/
					/*------------------------debug------------------------*/
					throw std::runtime_error("Deleting a cell to the cell gain table fail.");
				}
			}
		}
		void addCellGainTable(long cellGain, Cell* cell) {

			if (_backupCells.count(cell->getCellNumber()) == 0) {
				auto retPair = _cellGainTable[cellGain].insert(make_pair(cell->getCellNumber(), cell));
				if (retPair.second != true) {
					throw std::runtime_error("Inserting a cell to the cell gain table fail.");
				}
			}
		}
		void deleteCellGainTable(long cellGain, Cell* cell) {

			if (this->_backupCells.count(cell->getCellNumber()) == 0) {
				int num = _cellGainTable[cellGain].erase(cell->getCellNumber());
				if (num == 0) {
					/*------------------------debug------------------------*/
					/*
					std::cout << "cell number = " << cell->getCellNumber() << ", cell gain = " << cell->getCellGain() << std::endl;
					for (auto it = _cellGainTable.rbegin(); it != _cellGainTable.rend(); ++it) {
						std::cout << it->first << std::endl;
						for (auto&& i : it->second) {

							if (i.second->getCellNumber().compare(cell->getCellNumber()) == 0) {
								std::cout << "1 cell number = " << i.second->getCellNumber() << ", cell gain = " << i.second->getCellGain() << std::endl;
							}
						}
					} // end for-loop

					for (auto it = _cellGainTable.rbegin(); it != _cellGainTable.rend(); ++it) {
						std::cout << "index:" << it->first << ",count:" << it->second.count(cell->getCellNumber()) << std::endl;
					} // end for-loop
					int count = _cellGainTable[cellGain].count(cell->getCellNumber());
					*/
					/*------------------------debug------------------------*/
					throw std::runtime_error("Deleting a cell to the cell gain table fail.");
				}
			}
		}
		void setMaximumThresholdInInGainTable(unsigned long long maximumThresholdInInGainTable) {
			this->_maximumThresholdInInGainTable = maximumThresholdInInGainTable;
		}
		//----------End of The Operations of Cell Gain Table----------

		// check constraint before moving the cell
		bool isAllowedToBeMoved(Cell* cell) {
			// Multi Cell Libraries
			if (this->hasDifferentTechBetweenDice()) {
				if (cell->isBelongToPartitionFrom()) {
					Cell* otherCell = this->_libraryDieB->getCell(cell->getCellName());
					return this->isAllowedToBeAddPartitionTo(otherCell);
				}
				else {
					Cell* otherCell = this->_libraryDieA->getCell(cell->getCellName());
					return this->isAllowedToBeAddPartitionFrom(otherCell);
				}
			}
			// Single Cell Library
			else {
				if (cell->isBelongToPartitionFrom()) {
					return this->isAllowedToBeAddPartitionTo(cell);
				}
				else {
					return this->isAllowedToBeAddPartitionFrom(cell);
				}
			}
		}

		// Finding a suitable base cell, it will be swapped later
		Cell* findSuitableCell() {

			Cell* baseCell = NULL;
			for (auto i = _cellGainTable.rbegin(); i != _cellGainTable.rend(); ++i) {

				std::unordered_map<std::string, Cell*> candidates = _cellGainTable[i->first];
				for (auto j = candidates.begin(); j != candidates.end(); ++j) {

					Cell* cell = j->second;
					if (this->isAllowedToBeMoved(cell)) {
						baseCell = cell;
					}
					else {
						if (ENABLE_THRESHOLD_COEFFICIENT) {
							cell->incrementThresholdInInGainTable();
							if (cell->getThresholdInInGainTable() > _maximumThresholdInInGainTable) {
								this->deleteCellGainTable(cell);
								this->_backupCells[cell->getCellNumber()] = cell;
							}
						}
					}
					if (baseCell != NULL) {
						break;
					} // end for-loops
				}

				if (baseCell != NULL) {
					break;
				}
			} // end for-loop
			return baseCell;
		}

		// This a step in Fiduccia¡VMattheyses algorithm
		// Get a suitable cell to be swapped
		Cell* getBaseCell() {

			Cell* baseCell = findSuitableCell();

			// Add cells to cell gain table from backups
			if (baseCell == NULL) {
				if (_backupCells.size() != 0) {
					for (auto& it : _backupCells) {
						if (it.second->getThresholdInInGainTable() <= this->_maximumThresholdInInGainTable) {
							auto retPair = _cellGainTable[it.second->getCellGain()].insert(make_pair(it.second->getCellNumber(), it.second));
							if (retPair.second != true) {
								throw std::runtime_error("Inserting a cell to the cell gain table fail.");
							}
						}
					}
					_backupCells.clear();
					return this->getBaseCell();
				}
			}

			if (baseCell != NULL && baseCell->isLocked()) {
				std::cout << baseCell->getCellGain() << " " << baseCell->getCellNumber() << std::endl;
			}
			return baseCell;
		}

		void setAllCells(std::unordered_map<std::string, Cell*> allCells) {
			this->_allCells = allCells;
		}
		std::unordered_map<std::string, Cell*> getAllCells() {
			return this->_allCells;
		}
		void setPartitioningFrom(std::unordered_map<std::string, Cell*> partitioningFrom) {
			this->_partitioningFrom = partitioningFrom;
		}
		std::unordered_map<std::string, Cell*> getPartitioningFrom() {
			return this->_partitioningFrom;
		}
		void setPartitioningTo(std::unordered_map<std::string, Cell*> partitioningTo) {
			this->_partitioningTo = partitioningTo;
		}
		std::unordered_map<std::string, Cell*> getPartitioningTo() {
			return this->_partitioningTo;
		}
		void setPartitioningNets(std::unordered_map<std::string, Net*> partitioningNets) {
			this->_partitioningNets = partitioningNets;
		}
		std::unordered_map<std::string, Net*> getPartitioningNets() {
			return this->_partitioningNets;
		}

		// Evaluate if add cell to cell gain table or not
		bool isExceedAverageArea(Cell* cell) {
			if (cell->isBelongToPartitionFrom()) {
				return cell->getArea() > _libraryDieA->getAverageArea();
			}
			else {
				return cell->getArea() > _libraryDieB->getAverageArea();
			}
		}

		// Check Partitioning ¡uFrom¡v constraint
		bool isAllowedToBeAddPartitionFrom(Cell* cell) {
			return this->_maximumAreaOfPartitionFrom >= _areaOfPartitionFrom + cell->getArea();
		}
		// Check Partitioning ¡uTo¡v constraint
		bool isAllowedToBeAddPartitionTo(Cell* cell) {
			return this->_maximumAreaOfPartitionTo >= _areaOfPartitionTo + cell->getArea();
		}

		// Add Cell to Partitioning ¡uFrom¡v
		void addCellToPartitioningFrom(Cell* cell) {
			
			if (this->_areaOfPartitionFrom + cell->getArea() > this->_maximumAreaOfPartitionFrom) {
				throw std::runtime_error("Error: Out of Area Boundary Partitioning ¡uFrom¡v");
			}
			auto retPair = this->_partitioningFrom.insert(std::make_pair(cell->getCellNumber(), cell));
			if (retPair.second == false) {
				throw std::runtime_error("Add cell to partitioning ¡uFrom¡v fail.");
			}
			this->_areaOfPartitionFrom += cell->getArea();
		}
		// Move Cell to another Partitioning Block
		void complementPartitioning(Cell* baseCell) {

			if (this->hasDifferentTechBetweenDice()) {
				if (baseCell->isBelongToPartitionFrom()) {
					Cell* otherCell = this->getCellFromLibraryDieB(baseCell->getCellName());
					this->complementPartitioningFrom(baseCell, otherCell);
				}
				else {
					Cell* otherCell = this->getCellFromLibraryDieA(baseCell->getCellName());
					this->complementPartitioningTo(baseCell, otherCell);
				}
			}
			else {
				if (baseCell->isBelongToPartitionFrom()) {
					this->complementPartitioningFrom(baseCell);
				}
				else {
					this->complementPartitioningTo(baseCell);
				}
			}
		}

		// DieA and DieB have different Tech Cell Library
		// Move Cell from Partitioning ¡uFrom¡v to ¡uTo¡v
		void complementPartitioningFrom(Cell* baseCell, Cell* otherCell) {

			int deleteNum = this->_partitioningFrom.erase(baseCell->getCellNumber());
			if (deleteNum == 0) {
				throw std::runtime_error("Cell doesn't exist in Partitioning ¡uFrom¡v");
			}
			this->_areaOfPartitionFrom -= baseCell->getArea();
			
			auto retPair = this->_partitioningTo.insert(std::make_pair(baseCell->getCellNumber(), baseCell));
			if (retPair.second == false) {
				throw std::runtime_error("Add cell to partitioning ¡uTo¡v fail.");
			}

			if (this->_areaOfPartitionTo + otherCell->getArea() > this->_maximumAreaOfPartitionTo) {
				throw std::runtime_error("Error: Out of Area Boundary Partitioning ¡uTo¡v");
			}
			baseCell->setArea(otherCell->getArea());
			this->_areaOfPartitionTo += baseCell->getArea();
		}

		// DieA and DieB have same Tech Cell Library
		// Move Cell from Partitioning ¡uFrom¡v to ¡uTo¡v
		void complementPartitioningFrom(Cell* baseCell) {

			int deleteNum = this->_partitioningFrom.erase(baseCell->getCellNumber());
			if (deleteNum == 0) {
				throw std::runtime_error("Cell doesn't exist in Partitioning ¡uFrom¡v");
			}
			this->_areaOfPartitionFrom -= baseCell->getArea();

			auto retPair = this->_partitioningTo.insert(std::make_pair(baseCell->getCellNumber(), baseCell));
			if (retPair.second == false) {
				throw std::runtime_error("Add cell to partitioning ¡uTo¡v fail.");
			}

			if (this->_areaOfPartitionTo + baseCell->getArea() > this->_maximumAreaOfPartitionTo) {
				throw std::runtime_error("Error: Out of Area Boundary Partitioning ¡uTo¡v");
			}
			this->_areaOfPartitionTo += baseCell->getArea();
		}

		// Add Cell to Partitioning ¡uTo¡v
		void addCellToPartitioningTo(Cell* cell) {
			
			if (this->_areaOfPartitionTo + cell->getArea() > this->_maximumAreaOfPartitionTo) {
				throw std::runtime_error("Error: Out of Area Boundary Partitioning ¡uTo¡v");
			}
			auto retPair = this->_partitioningTo.insert(std::make_pair(cell->getCellNumber(), cell));
			if (retPair.second == false) {
				throw std::runtime_error("Add cell to partitioning ¡uTo¡v fail.");
			}
			this->_areaOfPartitionTo += cell->getArea();
		}

		// DieA and DieB have different Tech Cell Library
		// Move Cell from Partitioning ¡uTo¡v to ¡uFrom¡v
		void complementPartitioningTo(Cell* baseCell, Cell* otherCell) {

			int deleteNum = this->_partitioningTo.erase(baseCell->getCellNumber());
			if (deleteNum == 0) {
				throw std::runtime_error("Cell doesn't exist in Partitioning ¡uTo¡v");
			}
			this->_areaOfPartitionTo -= baseCell->getArea();

			auto retPair = this->_partitioningFrom.insert(std::make_pair(baseCell->getCellNumber(), baseCell));
			if (retPair.second == false) {
				throw std::runtime_error("Add cell to partitioning ¡uTo¡v fail.");
			}

			if (this->_areaOfPartitionFrom + otherCell->getArea() > this->_maximumAreaOfPartitionFrom) {
				throw std::runtime_error("Error: Out of Area Boundary Partitioning ¡uFrom¡v");
			}
			baseCell->setArea(otherCell->getArea());
			this->_areaOfPartitionFrom += otherCell->getArea();
		}

		// DieA and DieB have same Tech Cell Library
		// Move Cell from Partitioning ¡uTo¡v to ¡uFrom¡v
		void complementPartitioningTo(Cell* baseCell) {

			int deleteNum = this->_partitioningTo.erase(baseCell->getCellNumber());
			if (deleteNum == 0) {
				throw std::runtime_error("Cell doesn't exist in Partitioning ¡uTo¡v");
			}
			this->_areaOfPartitionTo -= baseCell->getArea();

			auto retPair = this->_partitioningFrom.insert(std::make_pair(baseCell->getCellNumber(), baseCell));
			if (retPair.second == false) {
				throw std::runtime_error("Add cell to partitioning ¡uTo¡v fail.");
			}

			if (this->_areaOfPartitionFrom + baseCell->getArea() > this->_maximumAreaOfPartitionFrom) {
				throw std::runtime_error("Error: Out of Area Boundary Partitioning ¡uFrom¡v");
			}
			this->_areaOfPartitionFrom += baseCell->getArea();
		}
};

#endif /* PARTIONING_H */