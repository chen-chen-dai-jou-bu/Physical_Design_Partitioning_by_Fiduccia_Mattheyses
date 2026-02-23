#ifndef CELL_LIBRARY
#define CELL_LIBRARY

#include <iostream>
#include <unordered_map>

#include "Header.h"

class Library {
private:
	std::string _name;
	std::unordered_map<std::string, Cell*> _cells;
	unsigned long long _averageArea;
public:
	Library(std::string name, std::unordered_map<std::string, Cell*> cells, unsigned long long averageArea) {
		this->_name = name;
		this->_cells = cells;
		this->_averageArea = averageArea;
	}
	void setName(std::string name) {
		this->_name = name;
	}
	std::string getName() {
		return this->_name;
	}
	void setLibrary(std::unordered_map<std::string, Cell*> cells) {
		this->_cells = cells;
	}
	std::unordered_map<std::string, Cell*> getCells() {
		return this->_cells;
	}
	void setAverageArea(int averageArea) {
		this->_averageArea = averageArea;
	}
	unsigned long long getAverageArea() {
		return this->_averageArea;
	}
	Cell* getCell(std::string cellName) {
		
		if (_cells.count(cellName) == 0) {
			std::string values;
			for (auto&& i : _cells) {
				if (i.second->getCellName() == "MC1") {
					std::cout << "i.second->getCellName() length = " << i.second->getCellName().length() << std::endl;
					std::cout << "Find it!" << std::endl;
				}
				if ("MC1" == cellName) {
					std::cout << "Find it2!" << std::endl;
				}
				values += i.second->getCellName() + ",";
			}
			std::cout << "values = " << values << std::endl;
			std::cout << "library = " << _name << std::endl;
			std::cout << "cellName = " << cellName << std::endl;
			std::cout << "cellName length = " << cellName.length() << std::endl;
			std::cout << "count = " << _cells.count(cellName) << std::endl;
			for (char& c : cellName) {
				std::cout << "cellName = " << c << std::endl;
			}
		}
		return _cells[cellName];
	}
};

#endif /* CELL_LIBRARY */