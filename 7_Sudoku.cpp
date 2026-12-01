#include <iostream>
using namespace std;


bool isSafe(int grid[4][4],int row, int col,int num){
    for(int i=0;i<4;i++){
        if(grid[row][i] == num){
            return false;
        }
    }
    for(int i=0;i<4;i++){
        if(grid[i][col] == num){
            return false;
        }
    }
    int subGridSize = 2;
    int startRow = row - row%subGridSize;
    int startCol = col - col%subGridSize;
   
    for(int i=0;i<subGridSize;i++){
        for(int j=0;j<subGridSize;j++){
            if(grid[startRow+i][startCol+j] == num){
                return false;
            }
        }
       
    }
    return true;
}


bool solveSudoku(int grid[4][4]){
    int row,col;
    bool isEmpty = false;
   
    for(int i=0;i<4;i++){
        for(int j=0;j<4;j++){
            if(grid[i][j] == 0){
                isEmpty = true;
                row = i;
                col = j;
                break;
            }
        }
    }
    if (!isEmpty) {
        return true;
        }
       
       
    for(int num=1;num<=4;num++){
        if(isSafe(grid,row,col,num)){
            grid[row][col] = num;
           
            if(solveSudoku(grid)){
                return true;
               }
               
            grid[row][col] = 0;
           }
       }
       return false;
   
}


void printGrid(int grid[4][4]){
    for(int i=0;i<4;i++){
        for(int j=0;j<4;j++){
            cout<<grid[i][j]<<" ";
        }
        cout<<endl;
    }
}


int main(){
    int grid[4][4];
    cout<<"Enter Sudoku puzzle (4x4), input 0 for empty : ";
    for(int i=0;i<4;i++){
        for(int j=0;j<4;j++){
            cin>>grid[i][j];
        }
    }
   
    if(solveSudoku(grid)){
        cout<<"Sudoku Solved : \n";
        printGrid(grid);
    }
    else{
        cout<<"Sudoku not solved\n";
    }
}
