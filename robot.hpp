#pragma once

constexpr int ROBOT_ROWS = 7;
constexpr int ROBOT_COLS = 17;

class Robot {
private:
    int row = 3;
    int column = 8;
public:
    void moveOneStep(int rowStep, int columnStep) {
        int nextRow = row + rowStep;
        int nextColumn = column + columnStep;
        if (nextRow >= 0 && nextRow < ROBOT_ROWS &&
            nextColumn >= 0 && nextColumn < ROBOT_COLS) {
            row = nextRow;
            column = nextColumn;
        }
    }

    int getRow() const {
        return row;
    }

    int getColumn() const {
        return column;
    }
};
