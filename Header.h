#ifndef HEADER
#define HEADER

#include <iostream>
#include <unordered_map>

class Net;
class Cell;

class Net {
	private:
		std::string _net_number;
		int _net_with_cells_size = 0;

		int _number_of_cells_in_partitioning_from = 0;
		int _number_of_cells_in_partitioning_to = 0;

		std::unordered_map<std::string, Cell*> _cellPointers = {};
	public:
		Net() {
			// throw std::runtime_error("Error: Not Allowed to be called without argument");
			// Programmer should construct a instance with cell name and area.
			// Not Allow to be call.
		}
		Net(std::string netNumber, int netWithCellsSize) {
			this->_net_number = netNumber;
			this->_net_with_cells_size = netWithCellsSize;
		}
		std::string getNetNumber() {
			return this->_net_number;
		}
		int getNetWithCellsSize() {
			return this->_net_with_cells_size;
		}
		void setNumberOfCellsInPartitioningFrom(int numberOfCellsInPartitioningFrom) {
			this->_number_of_cells_in_partitioning_from = numberOfCellsInPartitioningFrom;
		}
		int getNumberOfCellsInPartitioningFrom() {
			return this->_number_of_cells_in_partitioning_from;
		}
		void setNumberOfCellsInPartitioningTo(int numberOfCellsInPartitioningTo) {
			this->_number_of_cells_in_partitioning_to = numberOfCellsInPartitioningTo;
		}
		void incrementNumberOfCellsInPartitioningFrom() {
			this->_number_of_cells_in_partitioning_from++;
		}
		void decrementNumberOfCellsInPartitioningFrom() {
			this->_number_of_cells_in_partitioning_from--;
		}
		int getNumberOfCellsInPartitioningTo() {
			return _number_of_cells_in_partitioning_to;
		}
		void incrementNumberOfCellsInPartitioningTo() {
			this->_number_of_cells_in_partitioning_to++;
		}
		void decrementNumberOfCellsInPartitioningTo() {
			this->_number_of_cells_in_partitioning_to--;
		}

		void setCellPointers(std::unordered_map<std::string, Cell*> cellPointers);
		std::unordered_map<std::string, Cell*> getCellPointers();

		// Add cell which is connected to net.
		void addCellToNet(Cell* cell, bool isPartitionFrom);
};

class Cell {
	private:
		// The basic info from cell library
		std::string _cell_number;
		std::string _cell_name;
		unsigned long long _area = 0;

		//----The following variables are used in Fiduccia¡VMattheyses algorithm----
		long _cellGain = 0;
		
		// 1 = cell is in partitioning ¡uFrom¡v, 0 = cell is in partitioning ¡uTo¡v
		bool _isBelongToPartitionFrom = false;
		
		// 0 = unLocked, 1 = locked
		bool _isLocked = false;

		// Storing the positions of nets
		std::unordered_map<std::string, Net*> _netPointers = {};

		// If this cell is not allowed to be swapped when choosing a base cell, this value will increment.
		// If this cell is always not allowed to be swapped. This Cell will be add to backupCells
		unsigned long long _thresholdInInGainTable = 0;
		//---------------------------------------------------------------------------
	public:
		std::unordered_map<std::string, Cell*>::iterator _iteratorInCellGainTable;

		Cell() {
			std::cout << "Class Cell default constructor is called.";
			// throw std::runtime_error("Error: Not Allowed to be called without argument");
			// Programmer should construct a instance with cell name and area.
			// Not Allow to be call.
		}
		Cell(std::string cellName, unsigned long long area) {
			this->_cell_name = cellName;
			this->_area = area;
		}
		// This Constructor will be used in initialize partitioning
		Cell(std::string cellName, unsigned long long area, std::string cellNumber, bool isBelongToPartitionFrom) {
			this->_cell_name = cellName;
			this->_area = area;
			this->_cell_number = cellNumber;
			this->_isBelongToPartitionFrom = isBelongToPartitionFrom;
		}
		void setCellNumber(std::string cellNumber) {
			this->_cell_number = cellNumber;
		}
		std::string getCellNumber() {
			return this->_cell_number;
		}
		std::string getCellName() {
			return this->_cell_name;
		}
		void setArea(unsigned long long area) {
			this->_area = area;
		}
		unsigned long long getArea() {
			return this->_area;
		}
		void setThresholdInInGainTable(unsigned long long thresholdInInGainTable) {
			this->_thresholdInInGainTable = thresholdInInGainTable;
		}
		unsigned long long getThresholdInInGainTable() {
			return this->_thresholdInInGainTable;
		}
		void incrementThresholdInInGainTable() {
			++this->_thresholdInInGainTable;
		}
		void setIsLocked(bool isLocked) {
			this->_isLocked = isLocked;
		}
		bool isLocked() {
			return this->_isLocked;
		}
		bool isBelongToPartitionFrom() {
			return this->_isBelongToPartitionFrom;
		}
		void setIsBelongToPartitionFrom(bool isBelongToPartitionFrom) {
			this->_isBelongToPartitionFrom = isBelongToPartitionFrom;
		} 
		void setCellGain(long cellGain) {
			this->_cellGain = cellGain;
		}
		long getCellGain() {
			return this->_cellGain;
		}
		void incrementCellGain() {
			++this->_cellGain;
		}
		void decrementCellGain() {
			--this->_cellGain;
		}
		std::unordered_map<std::string, Net*> getNetPointers();

		// Add net which is connected to cell.
		void addNetToCell(Net* net);
};

inline void Net::setCellPointers(std::unordered_map<std::string, Cell*> cellPointers) {
	this->_cellPointers = cellPointers;
}

inline std::unordered_map<std::string, Cell*> Net::getCellPointers() {
	return this->_cellPointers;
}

void Net::addCellToNet(Cell* cell, bool isBelongToPartitionFrom) {

	auto retPair = this->_cellPointers.insert(std::make_pair(cell->getCellNumber(), cell));
	if (retPair.second == false) {
		throw std::runtime_error("Inserting a cell to the net fail.");
	}

	if (isBelongToPartitionFrom) {
		_number_of_cells_in_partitioning_from++;
	}
	else {
		_number_of_cells_in_partitioning_to++;
	}
}

inline std::unordered_map<std::string, Net*> Cell::getNetPointers() {
	return this->_netPointers;
}

void Cell::addNetToCell(Net* net) {

	// We can replace under line with ¡uauto retPair = this->cellPointers.insert(std::make_pair(cell.getCellNumber(), &cell));¡v
	std::pair<std::unordered_map<std::string, Net*>::iterator, bool> retPair;
	retPair = this->_netPointers.insert(std::make_pair(net->getNetNumber(), net));

	if (retPair.second == false) {
		throw std::runtime_error("Inserting a net to the cell fail.");
	}
}

#endif /* HEADER */