#include "globals.h"

inline float avrg(const int r , const int c){
    return (old[r][c-1] + old[r][c+1] + old[r-1][c] + old[r+1][c])/4.0F ;
}

void naive(const int time){

    for(int t = 1; t<=time; ++t){
      for(int j = 1; j<C-1; ++j){
        for(int i = 1; i<R-1; ++i){
           nw[i][j] = avrg(i , j);
        }
    }
    swap(old , nw);
}


}
