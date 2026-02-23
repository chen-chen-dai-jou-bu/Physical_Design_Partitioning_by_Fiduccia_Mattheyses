#ifndef SETTING_PARAMETERS
#define SETTING_PARAMETERS

// 0 - Randomly put cell to DieA/DieB, 1 = Put cell to DieA/DieB by comparing area from cell library
bool INITAL_PARTITIONING_STYLE = true;

// If we always choose a cell in cell gain and it cannot satisfy the constraint, We will prohibit this cell from staying in the cell gain table.
bool  ENABLE_THRESHOLD_COEFFICIENT = 1;
unsigned long THRESHOLD_COEFFICIENT = 500;

// If the difference between partial sum and maximum partial sum too large, we will terminate optimization and return the result.
unsigned long MAXIMUM_DIFFERENCE_PARTIAL_SUM_COEFFICIENT = 1000;

// 1 = We will not add a too large cell into the the cell gain table when initializing.
bool ENABLE_USE_CELL_GAIN_BACKUPS = true;

// Time Limit in this program. This program will be limited to finish within 5 minutes.
const double TIME_LIMIT = 260; // 260s
double RUNNING_START;
bool COUNTINED_ITERATING_FM = true;

#endif /* SETTING_PARAMETERS */