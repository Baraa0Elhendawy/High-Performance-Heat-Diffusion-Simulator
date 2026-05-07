#include "globals.h"

alignas(32) float grid1[R][C];
alignas(32) float grid2[R][C];

float (*old)[C] = grid1;
float (*nw)[C] = grid2;


void setup(){

    for(int i = 0; i<R; ++i)
       for(int j = 0; j<C; ++j)
             old[i][j] = nw[i][j] = 0;

  
   old[2007][2007] = 1000.5F;
   
}     



void print_window(){
    for(int i = 2004; i<=2010; ++i){
      for(int j = 2004; j<=2010; ++j){
        cout << old[i][j] << "        ";
      }
      cout<<"\n\n\n";
    }
}

std::size_t benchmark(void (*func)(const int), int arg) {
    auto start = chrono::high_resolution_clock::now();
    func(arg);
    auto end = chrono::high_resolution_clock::now();
    auto ns = chrono::duration_cast<chrono::nanoseconds>(end - start);
    return static_cast<std::size_t>(ns.count());

}    

int main(){
    setup();
    auto t1 = benchmark(naive, 500);
    save_ppm("naive.ppm", old); 
    
    setup();
    auto t2 = benchmark(optimized, 500);
    save_ppm("optimized.ppm", old);
    
    cout << "Naive Time:  " << t1 << "         Optimized Time:  " << t2 << endl;
    cout << "Speedup = " << t1/t2 << endl;

    return 0;
}